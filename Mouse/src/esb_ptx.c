#include "esb_ptx.h"
LOG_MODULE_REGISTER(esb_ptx, LOG_LEVEL_DBG);
#define _RADIO_SHORTS_COMMON                                                   \
	(RADIO_SHORTS_READY_START_Msk | RADIO_SHORTS_END_DISABLE_Msk |         \
	 RADIO_SHORTS_ADDRESS_RSSISTART_Msk |                                  \
	 RADIO_SHORTS_DISABLED_RSSISTOP_Msk)


static bool ready = true;
struct k_timer esb_timer;
static struct esb_payload rx_payload;
static struct esb_payload tx_payload = ESB_CREATE_PAYLOAD(0,
	0x01, 0x00, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08);

void event_handler(struct esb_evt const *event) {
    ready = true;

    switch (event->evt_id) {
        case ESB_EVENT_TX_SUCCESS:
            LOG_DBG("TX SUCCESS EVENT %u attempts", event->tx_attempts);
            mouse_clear_motion();
            break;
        case ESB_EVENT_TX_FAILED:
            LOG_DBG("TX FAILED EVENT");
            break;
        case ESB_EVENT_RX_RECEIVED:
            while (esb_read_rx_payload(&rx_payload) == 0) {
                LOG_DBG("Packet received");
            }
            break;
    }
}

void esb_timer_work_handler(struct k_work *work)
{   
    //if (ready) {
        //ready = false;
        mouse_snapshot(&tx_state);
        tx_payload.pipe = 0;
        tx_payload.length = 6;
        tx_payload.data[0] = tx_state.type;
        tx_payload.data[1] = tx_state.buttons;
        sys_put_le16(tx_state.dx, &tx_payload.data[2]);
        sys_put_le16(tx_state.dy, &tx_payload.data[4]);

        //LOG_INF("rx/ry: %hd/%hd", sys_get_le16(&tx_payload.data[2]), sys_get_le16(&tx_payload.data[4]));

        int err = esb_write_payload(&tx_payload);
        if (err) {
            LOG_ERR("Payload write failed, %d", err);
        }
    //}
}

K_WORK_DEFINE(esb_work, esb_timer_work_handler);

void esb_timer_handler(struct k_timer *timer)
{
    if (!mouse_change) {
        //LOG_INF("no change");
        return;
    }
    k_work_submit(&esb_work);
}

K_TIMER_DEFINE(esb_timer, esb_timer_handler, NULL);


int esb_initialize(void) {
    int err;
    //Change later
    uint8_t base_addr_0[4] = {0xE7, 0xE7, 0xE7, 0xE7};
	uint8_t base_addr_1[4] = {0xC2, 0xC2, 0xC2, 0xC2};
	uint8_t addr_prefix[8] = {0xE7, 0xC2, 0xC3, 0xC4, 0xC5, 0xC6, 0xC7, 0xC8};

    struct esb_config config = ESB_DEFAULT_CONFIG;
    config.protocol = ESB_PROTOCOL_ESB_DPL;
    config.mode = ESB_MODE_PTX;
    config.event_handler = event_handler;
    config.bitrate = ESB_BITRATE_2MBPS;
    config.crc = ESB_CRC_16BIT;
    config.retransmit_delay = 600;
    config.tx_mode = ESB_TXMODE_AUTO;
    config.payload_length = 6;
    config.selective_auto_ack = true;
    config.use_fast_ramp_up = true;

    err = esb_init(&config);
    if (err) {
        LOG_ERR("Failed to initialize ESB, %d", err);
        return err;
    }

    err = esb_set_base_address_0(base_addr_0);
	if (err) {
		return err;
	}

	err = esb_set_base_address_1(base_addr_1);
	if (err) {
		return err;
	}

	err = esb_set_prefixes(addr_prefix, ARRAY_SIZE(addr_prefix));
	if (err) {
		return err;
	}
    LOG_INF("ESB Initiallization complete");
    LOG_INF("Sending test packet");
    tx_payload.noack = false;

    k_timer_start(&esb_timer, K_MSEC(1), K_MSEC(1));

    return 0;
}

