#ifndef ESB_PRX__H_
#define ESB_PRX__H_

#include <zephyr/devicetree.h>
#include <zephyr/logging/log.h>
#include <esb.h>
#include <zephyr/kernel.h>
#include <zephyr/types.h>
#include <zephyr/pm/device_runtime.h>
#include <zephyr/drivers/gpio.h>
#include "usb_hid.h"

int esb_initialize(void);
extern struct esb_payload tx_payload;

#endif