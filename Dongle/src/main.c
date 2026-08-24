#include "esb_prx.h"
#include "usb_hid.h"
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(dongle, LOG_LEVEL_WRN);

int main () {
    esb_initialize();
    usb_hid_initialize();
    while (1)
    {
        usb_hid_submit_report();
    }
}