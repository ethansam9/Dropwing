#include "buttons.h"

LOG_MODULE_REGISTER(buttons, LOG_LEVEL_INF);

#define LEFT_NO_NODE DT_ALIAS(leftno)
static const struct gpio_dt_spec btn_left = GPIO_DT_SPEC_GET(LEFT_NO_NODE, gpios);
static struct gpio_callback buttonL_cb_data;

#define RIGHT_NO_NODE DT_ALIAS(rightno)
static const struct gpio_dt_spec btn_right = GPIO_DT_SPEC_GET(RIGHT_NO_NODE, gpios);
static struct gpio_callback buttonR_cb_data;

void buttonL_callback(const struct device *dev, struct gpio_callback *cb, uint32_t pins) {
	bool button_state = gpio_pin_get_dt(&btn_left);
	LOG_INF("Left: %u", button_state);
    mouse_button_update(0, button_state);
}

void buttonR_callback(const struct device *dev, struct gpio_callback *cb, uint32_t pins) {
	bool button_state = gpio_pin_get_dt(&btn_right);
	LOG_INF("Right: %u", button_state);
    mouse_button_update(1, button_state);
}

void gpio_init() {
	int ret;
	if (!device_is_ready(btn_left.port)) {
		LOG_ERR("BUTTON PORT NOT READY");
		return;
	}

	ret = gpio_pin_configure_dt(&btn_left, GPIO_INPUT);
	if (ret < 0) {
		LOG_ERR("GPIO PIN CFG FAILED");
		return;
	}

	ret = gpio_pin_interrupt_configure_dt(&btn_left, GPIO_INT_EDGE_BOTH);
	if (ret < 0) {
		LOG_ERR("GPIO INTERRUPT CFG FAILED");
		return;
	}

	gpio_init_callback(&buttonL_cb_data, buttonL_callback, BIT(btn_left.pin));
	gpio_add_callback(btn_left.port, &buttonL_cb_data);

	ret = gpio_pin_configure_dt(&btn_right, GPIO_INPUT);
	if (ret < 0) {
		LOG_ERR("GPIO PIN CFG FAILED");
		return;
	}

	ret = gpio_pin_interrupt_configure_dt(&btn_right, GPIO_INT_EDGE_BOTH);
	if (ret < 0) {
		LOG_ERR("GPIO INTERRUPT CFG FAILED");
		return;
	}

	gpio_init_callback(&buttonR_cb_data, buttonR_callback, BIT(btn_right.pin));
	gpio_add_callback(btn_right.port, &buttonR_cb_data);

	LOG_INF("GPIO INIT");
}
