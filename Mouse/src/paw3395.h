#ifndef PAW3395__H_
#define PAW3395__H_

#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/spi.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/sys/byteorder.h>
#include <zephyr/logging/log.h>

#include "paw3395_registers.h"
#include "mouse.h"

struct paw3395_data {
    const struct device         *dev;
	struct gpio_callback        irq_gpio_cb;
	struct k_spinlock           lock;
	int16_t                     dx;
	int16_t                     dy;
	sensor_trigger_handler_t    data_ready_handler;
	struct k_work               trigger_handler_work;
	struct k_work_delayable     init_work;
	int							async_init_step;
	int                         err;
	bool                        ready;
	int64_t                     last_smp_time;
    int64_t                     last_rpt_time;
};

struct paw3395_config {
	struct gpio_dt_spec irq_gpio;
	struct spi_dt_spec bus;
	struct gpio_dt_spec cs_gpio;
};

// helper functions
// int paw3395_cs(const struct device *dev, bool enable);
// int paw3395_reg_read(const struct device *dev, uint8_t reg, uint8_t *buf);
// int paw3395_reg_write(const struct device *dev, uint8_t reg, uint8_t val);
// int paw3395_motion_burst_read(const struct device *dev, uint8_t *buf, size_t burst_size);

// // configuration
// int paw3395_set_mode(const struct device *dev, enum mode mode);
// int paw3395_set_cpi(const struct device *dev, uint16_t cpi);
// int paw3395_ripple_ctrl(const struct device *dev, bool enable);
// int paw3395_angle_snap(const struct device *dev, bool enable);

// // Asynchronous initialization
// int paw3395_async_init_power_up(const struct device *dev);
// int paw3395_async_init_fw_load(const struct device *dev);
// int paw3395_async_init_configure(const struct device *dev);
// void paw3395_async_init(struct k_work *work);

// int paw3395_report_data(const struct device *dev);
// int paw3395_set_interrupt(const struct device *dev, const bool en);
// void paw3395_gpio_callback(const struct device *gpiob, struct gpio_callback *cb, uint32_t pins);
// void paw3395_work_callback(struct k_work *work);
// int paw3395_init_irq(const struct device *dev);
int paw3395_init(const struct device *dev);
#endif