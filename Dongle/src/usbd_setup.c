#include "usbd_setup.h"

LOG_MODULE_REGISTER(usbd, LOG_LEVEL_INF);

static const char *const blocklist[] = {
    "dfu_dfu",
    NULL,
};

USBD_DEVICE_DEFINE(dropwing_usbd, DEVICE_DT_GET(DT_NODELABEL(zephyr_udc0)), 0x2fe3, 0x0001);

USBD_DESC_LANG_DEFINE(dropwing_lang);
USBD_DESC_MANUFACTURER_DEFINE(dropwing_mfr, "EJS");
USBD_DESC_PRODUCT_DEFINE(dropwing_product, "Mouse");
//IF_ENABLED(CONFIG_HWINFO, (USBD_DESC_SERIAL_NUMBER_DEFINE(dropwing_sn)));

USBD_DESC_CONFIG_DEFINE(fs_cfg_desc, "FS Configuration");
//USBD_DESC_CONFIG_DEFINE(hs_cfg_desc, "HS Configuration");


USBD_CONFIGURATION_DEFINE(dropwing_cfg, USB_SCD_REMOTE_WAKEUP, 125, &fs_cfg_desc);

static const struct usb_bos_capability_lpm bos_cap_lpm = {
    .bLength = sizeof(struct usb_bos_capability_lpm),
    .bDescriptorType = USB_DESC_DEVICE_CAPABILITY,
    .bDevCapabilityType = USB_BOS_CAPABILITY_EXTENSION,
    .bmAttributes = 0UL,
};

USBD_DESC_BOS_DEFINE(dropwing_usbext, sizeof(bos_cap_lpm), &bos_cap_lpm);

static void usbd_fix_code_triple(struct usbd_context *uds_ctx, const enum usbd_speed speed) {
    usbd_device_set_code_triple(uds_ctx, speed, 0, 0, 0);
}

struct usbd_context *usbd_setup_device(usbd_msg_cb_t msg_cb) {
    int err;
    err = usbd_add_descriptor(&dropwing_usbd, &dropwing_lang);
	if (err) {
		LOG_ERR("Failed to initialize language descriptor (%d)", err);
		return NULL;
	}

	err = usbd_add_descriptor(&dropwing_usbd, &dropwing_mfr);
	if (err) {
		LOG_ERR("Failed to initialize manufacturer descriptor (%d)", err);
		return NULL;
	}

	err = usbd_add_descriptor(&dropwing_usbd, &dropwing_product);
	if (err) {
		LOG_ERR("Failed to initialize product descriptor (%d)", err);
		return NULL;
	}

    err = usbd_add_configuration(&dropwing_usbd, USBD_SPEED_FS, &dropwing_cfg);
    if (err) {
        LOG_ERR("Failed to add Full-Speed configuration");
        return NULL;
    }
    
    err = usbd_register_all_classes(&dropwing_usbd, USBD_SPEED_FS, 1, blocklist);
    if (err) {
        LOG_ERR("Failed to add register classes");
        return NULL;
    }

    usbd_fix_code_triple(&dropwing_usbd, USBD_SPEED_FS);
    usbd_self_powered(&dropwing_usbd, false);
    if (msg_cb != NULL) {
        err = usbd_msg_register_cb(&dropwing_usbd, msg_cb);
        if (err) {
            LOG_ERR("Failed to register message callback");
            return NULL;
        }
    }

    (void)usbd_device_set_bcd_usb(&dropwing_usbd, USBD_SPEED_FS, 0x0201);

	err = usbd_add_descriptor(&dropwing_usbd, &dropwing_usbext);
	if (err) {
		LOG_ERR("Failed to add USB 2.0 Extension Descriptor");
		return NULL;
	}

	return &dropwing_usbd;
} 

struct usbd_context *usbd_init_device(usbd_msg_cb_t msg_cb) {
    int err;

    if (usbd_setup_device(msg_cb) == NULL) {
        return NULL;
    }
    err = usbd_init(&dropwing_usbd);
    if (err) {
        LOG_ERR("Failed to initialize USBD: %d", err);
        return NULL;
    }

    return &dropwing_usbd;
}
