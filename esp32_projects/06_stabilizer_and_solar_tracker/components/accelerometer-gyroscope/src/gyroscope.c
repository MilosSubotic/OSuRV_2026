#include "config.h"
#include "gyroscope.h"

i2c_master_bus_handle_t bus_handle;

void i2c_init()
{
    i2c_master_bus_config_t i2c_conf = {
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .i2c_port = 0,
        .sda_io_num = I2C_SDA_PIN,
        .scl_io_num = I2C_SCL_PIN,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = false
    };

    ESP_ERROR_CHECK(i2c_new_master_bus(&i2c_conf, &bus_handle));
}

i2c_master_dev_handle_t mpu_handle;

void mpu6050_init()
{
    i2c_device_config_t mpu_conf = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = MPU6050_ADDR,
        .scl_speed_hz = 400000
    };

    ESP_ERROR_CHECK(
        i2c_master_bus_add_device(bus_handle, &mpu_conf, &mpu_handle)
    );
}