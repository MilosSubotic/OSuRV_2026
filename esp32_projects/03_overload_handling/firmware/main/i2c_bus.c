#include "i2c_bus.h"

#include "config.h"

static i2c_master_bus_handle_t s_bus;

void i2c_bus_init(void)
{
    const i2c_master_bus_config_t cfg = {
        .i2c_port = I2C_NUM_0,
        .sda_io_num = PIN_SDA,
        .scl_io_num = PIN_SCL,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true,
    };
    ESP_ERROR_CHECK(i2c_new_master_bus(&cfg, &s_bus));
}

i2c_master_dev_handle_t i2c_bus_add(uint8_t addr)
{
    const i2c_device_config_t d = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = addr,
        .scl_speed_hz = 400000,
    };
    i2c_master_dev_handle_t dev;
    ESP_ERROR_CHECK(i2c_master_bus_add_device(s_bus, &d, &dev));
    return dev;
}

esp_err_t i2c_bus_probe(uint8_t addr)
{
    return i2c_master_probe(s_bus, addr, 50);
}

esp_err_t i2c_bus_write(i2c_master_dev_handle_t dev, const uint8_t *data, size_t len)
{
    return i2c_master_transmit(dev, data, len, 100);
}

esp_err_t i2c_bus_write_read(i2c_master_dev_handle_t dev, const uint8_t *out, size_t out_len,
                             uint8_t *in, size_t in_len)
{
    return i2c_master_transmit_receive(dev, out, out_len, in, in_len, 100);
}
