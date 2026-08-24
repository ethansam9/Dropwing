#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/spi.h>
#include <zephyr/logging/log.h>

#include <stdbool.h>
#include "buttons.h"
#include "paw3395.h"
#include "esb_ptx.h"
#include "mouse.h"

#define CS DT_ALIAS(cs)
static const struct gpio_dt_spec cs = GPIO_DT_SPEC_GET(CS, gpios);
#define DT_DRV_COMPAT pixart_paw3395
#define PAW_NODE DT_NODELABEL(paw3395)
static struct paw3395_data sensor_data;
static const struct paw3395_config config = {
	.irq_gpio = GPIO_DT_SPEC_INST_GET(0, irq_gpios),
	.bus = {
		.bus = DEVICE_DT_GET(DT_INST_BUS(0)),
		.config = {	
			.frequency = DT_INST_PROP(0, spi_max_frequency),
			.operation = SPI_WORD_SET(8) | SPI_TRANSFER_MSB | SPI_MODE_CPOL | SPI_MODE_CPHA |SPI_OP_MODE_MASTER,
		},
	},
	.cs_gpio = cs
};
DEVICE_DT_DEFINE(PAW_NODE, paw3395_init, NULL, &sensor_data, &config, POST_KERNEL, CONFIG_SENSOR_INIT_PRIORITY, NULL);
const struct device *sensor = DEVICE_DT_GET(PAW_NODE);

LOG_MODULE_REGISTER(Dropwing, LOG_LEVEL_DBG);

int main(void)
{
	LOG_DBG("Start");
	gpio_init();
	paw3395_init(sensor);
	esb_initialize();
	while (1) {
		k_msleep(10000);
	}
}
