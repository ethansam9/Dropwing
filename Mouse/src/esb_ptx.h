#ifndef WIRELESS__H_
#define WIRELESS__H_

#include <zephyr/devicetree.h>
#include <zephyr/logging/log.h>
#include <esb.h>
#include <zephyr/kernel.h>
#include <zephyr/types.h>
#include <zephyr/pm/device_runtime.h>
#include <zephyr/sys/byteorder.h>
#include "mouse.h"

int esb_initialize();

#endif