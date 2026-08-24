#ifndef USBD_SETUP__H_
#define USBD_SETUP__H_

#include <stdint.h>

#include <zephyr/device.h>
#include <zephyr/usb/usbd.h>
#include <zephyr/usb/bos.h>

#include <zephyr/logging/log.h>

struct usbd_context *usbd_setup_device(usbd_msg_cb_t msg_cb);
struct usbd_context *usbd_init_device(usbd_msg_cb_t msg_cb);



#endif