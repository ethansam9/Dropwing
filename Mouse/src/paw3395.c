#include "paw3395.h"

LOG_MODULE_REGISTER(PAW3395, LOG_LEVEL_DBG);

int paw3395_cs(const struct device *dev, bool enable){
    const struct paw3395_config *config = dev->config;
    int err;
    if (!enable) {
        k_busy_wait(T_NCS_SCLK);
    }

    err = gpio_pin_set_dt(&config->cs_gpio, enable);
    if (err) {
        LOG_ERR("SPI CS ctrl FAILED");
    }

    if (enable) {
        k_busy_wait(T_NCS_SCLK);
    }

    return err;
}

int paw3395_reg_read(const struct device *dev, uint8_t reg, uint8_t *buf){
    int err;
    const struct paw3395_config *config = dev->config;

    __ASSERT((reg & SPI_WRITE_BIT) == 0, "Write bit set in reg: %b", reg);

    err = paw3395_cs(dev, true);
    if (err) {
        return err;
    }

    const struct spi_buf tx_buf = {
        .buf = &reg,
        .len = 1
    };
    const struct spi_buf_set tx = {
        .buffers = &tx_buf,
        .count = 1
    };

    err = spi_write_dt(&config->bus, &tx);
    if (err) {
        LOG_ERR("Reg read failed on SPI write");
        return err;
    }

    k_busy_wait(T_SRAD);

    const struct spi_buf rx_buf = {
        .buf = buf,
        .len = 1
    };
    const struct spi_buf_set rx = {
        .buffers = &rx_buf,
        .count = 1
    };

    err = spi_read_dt(&config->bus, &rx);
    if (err) {
        LOG_ERR("Reg read failed on SPI read");
        return err;
    }

    err = paw3395_cs(dev, false);
    if (err) {
        return err;
    }

    k_busy_wait(T_SRX);
    return 0;
}

int paw3395_reg_write(const struct device *dev, uint8_t reg, uint8_t val){
    int err;
    const struct paw3395_config *config = dev->config;

    __ASSERT((reg & SPI_WRITE_BIT) == 0, "Write bit set in reg: %b", reg);

    err = paw3395_cs(dev, true);
    if (err) {
        return err;
    }

    uint8_t buf[] = {
        SPI_WRITE_BIT | reg,
        val
    };
    const struct spi_buf tx_buf = {
        .buf = buf,
        .len = ARRAY_SIZE(buf)
    };
    const struct spi_buf_set tx = {
        .buffers = &tx_buf,
        .count = 1
    };

    err = spi_write_dt(&config->bus, &tx);
    if (err) {
        LOG_ERR("Reg write fialed on SPI write");
        return err;
    }

    k_busy_wait(T_SCLK_NCS_WR);

    err = paw3395_cs(dev, false);
    if (err) {
        return err;
    }

    k_busy_wait(T_SWX);

    return 0;
}

int paw3395_motion_burst_read(const struct device *dev, uint8_t *buf, size_t burst_size){
    int err;
    const struct paw3395_config *config = dev->config;

    // 1. Lower NCS 2. Wait for T_NCS_SCLK
    err = paw3395_cs(dev, true);
    if (err) {
        return err;
    }
    // 3. Send Motion Burst address
    uint8_t reg_buf[] = {
        PAW3395_REG_MOTION_BURST
    };
    const struct spi_buf tx_buf = {
        .buf = reg_buf,
        .len = ARRAY_SIZE(reg_buf)
    };
    const struct spi_buf_set tx = {
        .buffers = &tx_buf,
        .count = 1
    };

    err = spi_write_dt(&config->bus, &tx);
    if (err) {
        LOG_ERR("Motion burst failed on SPI write");
        return err;
    }
    // 4. Wait for T_SRAD
    k_busy_wait(T_SRAD);
    // 5. Read SPI data
    const struct spi_buf rx_buf = {
        .buf = buf,
        .len = burst_size
    };
    const struct spi_buf_set rx = {
        .buffers = &rx_buf,
        .count = 1
    };

    err = spi_read_dt(&config->bus, &rx);
    if (err) {
        return err;
    }

    err = paw3395_cs(dev, false);
    if (err) {
        return err;
    }

    k_busy_wait(T_BEXIT);
    return err;
}

int paw3395_set_mode(const struct device *dev, enum mode mode){
    int err = 0;
    uint8_t buf;
    paw3395_reg_read(dev, 0x40, &buf);

    switch (mode)
    {
        case HIGH_PERFORMACE:
            for (uint8_t i = 0; i < 21; i++) {
                paw3395_reg_write(dev, mode_hp[i].reg, mode_hp[i].value);
            }
            buf &= ~0x03; // bitmask to set bit[1:0] to 00
            err = paw3395_reg_write(dev, 0x40, buf);
            break;
        
        case LOW_POWER:
            for (uint8_t i = 0; i < 21; i++) {
                paw3395_reg_write(dev, mode_lp[i].reg, mode_lp[i].value);
            }
            //reg 0x40 bit[1:0] val 01
            buf |= 0x01;    // sets bit[0] to 1;
            buf &= ~0x02;   // sets bit[1] to 0;
            err = paw3395_reg_write(dev, 0x40, buf);
            break;

        case OFFICE:
            for (uint8_t i = 0; i < 21; i++) {
                paw3395_reg_write(dev, mode_office[i].reg, mode_office[i].value);
            }
            //reg 0x40 bit[1:0] val 10
            buf |= 0x02;    // sets bit[1] to 1;
            buf &= ~0x01;   // sets bit[0] to 0;
            err = paw3395_reg_write(dev, 0x40, buf);
            break;
        default:
            break;
    }

    return err;
}
int paw3395_set_cpi(const struct device *dev, uint16_t cpi) {
    int err;
    uint16_t res = (cpi/50) - 1;

    uint8_t high_byte = res >> 8; 
    uint8_t low_byte  = res & 0xFF;

    paw3395_reg_write(dev, PAW3395_REG_RES_X_H, high_byte);
    paw3395_reg_write(dev, PAW3395_REG_RES_X_L, low_byte);
    paw3395_reg_write(dev, PAW3395_REG_RES_Y_H, high_byte);
    paw3395_reg_write(dev, PAW3395_REG_RES_Y_L, low_byte);

    err = paw3395_reg_write(dev, PAW3395_REG_SET_RESOLUTION, 0x01);
    if (err) {
        LOG_ERR("Set resolution failed on write");
    }
    return err;
}
int paw3395_ripple_ctrl(const struct device *dev, bool enable) {
    int err;
    err = paw3395_reg_write(dev, PAW3395_REG_RIPPLE_CONTROL, enable);
    if (err) {
        LOG_DBG("Ripple control failed on write");
    }
    return err;
}
int paw3395_angle_snap(const struct device *dev, bool enable) {
    int err;
    err = paw3395_reg_write(dev, PAW3395_REG_ANGLE_SNAP, enable);
    if (err) {
        LOG_DBG("Angle snap failed on write");
    }
    return err;
}

int paw3395_set_interrupt(const struct device *dev, const bool en) {
    int err;
    const struct paw3395_config *config = dev->config;

    err = gpio_pin_interrupt_configure_dt(&config->irq_gpio, en ? GPIO_INT_LEVEL_ACTIVE : GPIO_INT_DISABLE);
    if (err) {
        LOG_ERR("Cannot set interrupt");
    }
    return err;
}

enum async_init_step {
    ASYNC_INIT_STEP_POWER_UP,         // power up reset
    ASYNC_INIT_STEP_FW_LOAD_START,    // load power-up initialzation settings, clear motion registers,
    ASYNC_INIT_STEP_CONFIGURE,        // set cpi and donwshift time (run, rest1, rest2)
    ASYNC_INIT_STEP_COUNT             // end flag
};

const int32_t async_init_delay[ASYNC_INIT_STEP_COUNT] = {
    [ASYNC_INIT_STEP_POWER_UP] = 50,
    [ASYNC_INIT_STEP_FW_LOAD_START] = 5,
    [ASYNC_INIT_STEP_CONFIGURE] = 1,
};

int paw3395_async_init_power_up(const struct device *dev){
    int err;

    err = paw3395_cs(dev, false);
    if (err) {
        return err;
    }
    err = paw3395_cs(dev, true);
    if (err) {
        return err;
    }

    err = paw3395_reg_write(dev, PAW3395_REG_POWER_UP_RESET, 0x5a);
    return err;
}

int paw3395_async_init_fw_load(const struct device *dev) {
    int err;
    uint8_t buf;
    uint8_t count = 0;

    for (uint16_t i = 0; i < 137; i++) {
        err = paw3395_reg_write(dev, power_up[i].reg, power_up[i].value);
    }
    k_busy_wait(1*1000);
    while (count < 60 && buf != 0x80) {
        err = paw3395_reg_read(dev, 0x6c, &buf);
        count++;
        k_busy_wait(1*1000);
    }
    if (count == 60 && buf !=0x80) {
        err = paw3395_reg_write(dev, 0x7f, 0x14);
        err = paw3395_reg_write(dev, 0x6c, 0x00);
        err = paw3395_reg_write(dev, 0x7f, 0x00);
    }

    paw3395_reg_write(dev, 0x22, 0x00);
    paw3395_reg_write(dev, 0x55, 0x00);
    paw3395_reg_write(dev, 0x7f, 0x07);
    paw3395_reg_write(dev, 0x40, 0x40);
    paw3395_reg_write(dev, 0x7f, 0x00);
    paw3395_reg_write(dev, 0x68, 0x01);

    for (uint8_t reg = 0x02; reg <= 0x06; reg++) {
        err = paw3395_reg_read(dev, reg, &buf);
    }
    return err;
}

int paw3395_async_init_configure(const struct device *dev) {
    int err;

    err = paw3395_set_mode(dev, HIGH_PERFORMACE);
    if (err) {
        LOG_ERR("Failed to set mode");
    }

    err = paw3395_set_cpi(dev, 800);
    if (err) {
        LOG_ERR("Failed to set cpi");
    }

    // err = paw3395_angle_snap(dev, false);
    // if (err) {
    //     LOG_ERR("Failed to set angle snap");
    // }

    // err = paw3395_ripple_ctrl(dev, false);
    // if (err) {
    //     LOG_ERR("Failed to set ripple control");
    // }

    return 0;
}

int (*const async_init_fn[ASYNC_INIT_STEP_COUNT])(const struct device *dev) = {
    [ASYNC_INIT_STEP_POWER_UP] = paw3395_async_init_power_up,
    [ASYNC_INIT_STEP_FW_LOAD_START] = paw3395_async_init_fw_load,
    [ASYNC_INIT_STEP_CONFIGURE] = paw3395_async_init_configure,
};


void paw3395_async_init(struct k_work *work) {
    struct k_work_delayable *work_delayable = (struct k_work_delayable *)work;
    struct paw3395_data *data = CONTAINER_OF(work_delayable, struct paw3395_data, init_work);
    const struct device *dev = data->dev;

    LOG_INF("PAW3395 async init step %d", data->async_init_step);

    data->err = async_init_fn[data->async_init_step](dev);
    if (data->err) {
        LOG_ERR("PAW3395 initialization failed in step %d", data->async_init_step);
    } else {
        data->async_init_step++;

        if (data->async_init_step == ASYNC_INIT_STEP_COUNT) {
            data->ready = true; 
            LOG_INF("PAW3395 initialized");
            paw3395_set_interrupt(dev, true);

            uint8_t buff;
            paw3395_reg_read(dev, PAW3395_REG_PRODUCT_ID, &buff);
            LOG_INF("Product ID: %x", buff);
        } else {
            k_work_schedule(&data->init_work, K_MSEC(async_init_delay[data->async_init_step]));
        }
    }
}

int paw3395_report_data(const struct device *dev) {
    struct paw3395_data *data = dev->data;
    uint8_t buf[PAW3395_MAX_BURST_SIZE];

    if(unlikely(!data->ready)) {
        LOG_WRN("Device not initialized");
        return -EBUSY;
    }

    int err = 0;
    err = paw3395_motion_burst_read(dev, buf, PAW3395_MAX_BURST_SIZE);
    if (err) {
        LOG_ERR("Failed reading motion burst");
        return err;
    }

    int16_t x = ((int16_t)sys_get_le16(&buf[PAW3395_DX_POS]));
    int16_t y = ((int16_t)sys_get_le16(&buf[PAW3395_DY_POS]));
    if (!x && !y) {
        return  0;
    }
    //LOG_DBG("x/y: %d/%d", x, y);
    data->dx = x;
    data->dy = y;
    int16_t rx = (int16_t)CLAMP(x, INT16_MIN, INT16_MAX);
    int16_t ry = (int16_t)CLAMP(y, INT16_MIN, INT16_MAX);
    mouse_motion_update(rx, ry);
    return err;
}

void paw3395_gpio_callback(const struct device *gpiob, struct gpio_callback *cb, uint32_t pins) {
    struct paw3395_data *data = CONTAINER_OF(cb, struct paw3395_data, irq_gpio_cb);
    const struct device *dev = data->dev;
    paw3395_set_interrupt(dev, false);
    k_work_submit(&data->trigger_handler_work);
}

void paw3395_work_callback(struct k_work *work) {
    struct paw3395_data *data = CONTAINER_OF(work, struct paw3395_data, trigger_handler_work);
    const struct device *dev = data->dev;
    paw3395_report_data(dev);
    paw3395_set_interrupt(dev, true);
}

int paw3395_init_irq(const struct device *dev) {
    int err;
    struct paw3395_data *data = dev->data;
    const struct paw3395_config *config = dev->config;

    if (!device_is_ready(config->irq_gpio.port)) {
        LOG_ERR("IRQ GPIO not ready");
        return -ENODEV;
    }

    err = gpio_pin_configure_dt(&config->irq_gpio, GPIO_INPUT);
    if (err) {
        LOG_ERR("Failed to configure IRQ GPIO");
        return err;
    }

    gpio_init_callback(&data->irq_gpio_cb, paw3395_gpio_callback, BIT(config->irq_gpio.pin));

    err = gpio_add_callback_dt(&config->irq_gpio, &data->irq_gpio_cb);
    if (err) {
        LOG_ERR("Failed to add IRQ GPIO callback");
    }

    return err;
}

int paw3395_init(const struct device *dev) {
    struct paw3395_data *data = dev->data;
    const struct paw3395_config *config = dev->config;
    int err;

    if (!spi_is_ready_dt(&config->bus)) {
        LOG_ERR("SPI not ready");
        return -ENODEV;
    }

    const struct gpio_dt_spec cs_gpio = config->cs_gpio;
    if(!device_is_ready(cs_gpio.port)) {
        LOG_ERR("SPI CS not ready");
        return -ENODEV;
    }

    err = gpio_pin_configure_dt(&cs_gpio, GPIO_OUTPUT_INACTIVE);
    if (err) {
        LOG_ERR("Cannot configure SPI CS GPIO");
        return err;
    }

    data->dev = dev;
    data->dx = 0;
    data->dy = 0;

    k_work_init(&data->trigger_handler_work, paw3395_work_callback);
    
    err = paw3395_init_irq(dev);
    if (err) {
        return err;
    }

    k_work_init_delayable(&data->init_work, paw3395_async_init);
    k_work_schedule(&data->init_work, K_MSEC(async_init_delay[data->async_init_step]));

    return err;
}