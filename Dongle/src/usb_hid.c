#include "usb_hid.h"

LOG_MODULE_REGISTER(usb_hid, LOG_LEVEL_INF);

//static const uint8_t hid_report_desc[] = HID_MOUSE_REPORT_DESC(2);
static const uint8_t hid_report_desc[] = {
    HID_USAGE_PAGE(HID_USAGE_GEN_DESKTOP),
    HID_USAGE(HID_USAGE_GEN_DESKTOP_MOUSE),
    HID_COLLECTION(HID_COLLECTION_APPLICATION),
            HID_USAGE(HID_USAGE_GEN_DESKTOP_POINTER),
            HID_COLLECTION(HID_COLLECTION_PHYSICAL),
                    /* Bits used for button signalling */
                    HID_USAGE_PAGE(HID_USAGE_GEN_BUTTON),
                    HID_USAGE_MIN8(1),
                    HID_USAGE_MAX8(2),
                    HID_LOGICAL_MIN8(0),
                    HID_LOGICAL_MAX8(1),
                    HID_REPORT_SIZE(1),
                    HID_REPORT_COUNT(2),
                    /* HID_INPUT (Data,Var,Abs) */
                    HID_INPUT(0x02),
                    /* Unused bits */
                    HID_REPORT_SIZE(8 - 2),
                    HID_REPORT_COUNT(1),
                    /* HID_INPUT (Cnst,Ary,Abs) */
                    HID_INPUT(1),
                    /* X and Y axis */
                    HID_USAGE_PAGE(HID_USAGE_GEN_DESKTOP),
                    HID_USAGE(HID_USAGE_GEN_DESKTOP_X),
                    HID_USAGE(HID_USAGE_GEN_DESKTOP_Y),
                    HID_LOGICAL_MIN16(0x00, 0x80),
                    HID_LOGICAL_MAX16(0xFF, 0x7F),
                    HID_REPORT_SIZE(16),
                    HID_REPORT_COUNT(2),
                    HID_INPUT(0x06),
                    /* Scroll */
                    HID_USAGE(HID_USAGE_GEN_DESKTOP_WHEEL),
                    HID_LOGICAL_MIN8(-127),
                    HID_LOGICAL_MAX8(127),
                    HID_REPORT_SIZE(8),
                    HID_REPORT_COUNT(1),
                    HID_INPUT(0x06),
            HID_END_COLLECTION,
    HID_END_COLLECTION, 
};

#define MOUSE_BTN_LEFT  0
#define MOUSE_BTN_RIGHT 1

enum mouse_report_idx {
	MOUSE_BTN_REPORT_IDX = 0,
	MOUSE_X_REPORT_IDX = 1,
	MOUSE_Y_REPORT_IDX = 3,
	MOUSE_WHEEL_REPORT_IDX = 5,
	MOUSE_REPORT_COUNT = 6,
};

K_MSGQ_DEFINE(mouse_msgq, MOUSE_REPORT_COUNT, 2, 1);
static bool mouse_ready;

static void mouse_iface_ready(const struct device *dev, const bool ready)
{
	LOG_INF("HID device %s interface is %s",
		dev->name, ready ? "ready" : "not ready");
	mouse_ready = ready;
}

static int mouse_get_report(const struct device *dev,
			 const uint8_t type, const uint8_t id, const uint16_t len,
			 uint8_t *const buf)
{
	LOG_WRN("Get Report not implemented, Type %u ID %u", type, id);

	return 0;
}

struct hid_device_ops mouse_ops = {
	.iface_ready = mouse_iface_ready,
	.get_report = mouse_get_report,
};

struct usbd_context *mouse_usbd;
const struct device *hid_dev;

int usb_hid_initialize() {
    int err;
    hid_dev = DEVICE_DT_GET_ONE(zephyr_hid_device);
    if (!device_is_ready(hid_dev)) {
        LOG_ERR("HID Device not ready");
        return -EIO;
    }

    err = hid_device_register(hid_dev, hid_report_desc, sizeof(hid_report_desc), &mouse_ops);
    if (err) {
        LOG_ERR("HID device register failed: %d", err);
        return err;
    }

    mouse_usbd = usbd_init_device(NULL);
    if (mouse_usbd == NULL) {
        LOG_ERR("USB device init failed");
        return -ENODEV;
    }

    err = usbd_enable(mouse_usbd);
    if (err) {
        LOG_ERR("Failed to enable device support: %d", err);
        return err;
    }

    LOG_DBG("USB Device support enabled");
    return err;
}

int usb_hid_create_report(struct esb_payload *payload) {
    static uint8_t  hid_report[6];
    int16_t dx = (int16_t)sys_get_le16(&payload->data[2]);
    int16_t dy = (int16_t)sys_get_le16(&payload->data[4]);

    hid_report[0] = payload->data[1];

    sys_put_le16((int16_t)dx, &hid_report[1]);
    sys_put_le16((int16_t)dy, &hid_report[3]);
    hid_report[5] = 0;
    int err = k_msgq_put(&mouse_msgq, hid_report, K_NO_WAIT);
    if (err) {
		LOG_ERR("Failed to put new input event");
	}
    return err;
}

int usb_hid_submit_report() {
    int err;
    UDC_STATIC_BUF_DEFINE(report, MOUSE_REPORT_COUNT);
    k_msgq_get(&mouse_msgq, &report, K_FOREVER);
    if (!mouse_ready) {
        LOG_INF("USB HID device not ready");
    }
    err = hid_device_submit_report(hid_dev, MOUSE_REPORT_COUNT, report);
    if (err) {
        LOG_ERR("HID submit report error: %d", err);
    }
    return err;
}
