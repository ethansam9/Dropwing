#ifndef USB_HID__H_
#define USB_HID__H_

#include "usbd_setup.h"

#include <string.h>

#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/input/input.h>
#include <zephyr/sys/util.h>
#include <esb.h>

#include <zephyr/usb/usbd.h>
#include <zephyr/usb/class/usbd_hid.h>
#include <zephyr/logging/log.h>

int usb_hid_initialize();
int usb_hid_create_report(struct esb_payload *payload);
int usb_hid_submit_report();

#endif