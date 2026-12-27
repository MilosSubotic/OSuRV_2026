#include "driver/gpio.h"
#include "bt_spp_acceptor.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/i2c_master.h"
#include "esp_err.h"

#define GPIO_CONFIG_PHOTOSENSOR(pin1, pin2, pin3, pin4) \
    {                                                   \
        .pin_bit_mask = (1ULL << (pin1))|               \
                        (1ULL << (pin2))|               \
                        (1ULL << (pin3))|               \
                        (1ULL << (pin4)),               \
        .mode = GPIO_MODE_INPUT,                        \
        .pull_up_en = GPIO_PULLUP_DISABLE,              \
        .pull_down_en = GPIO_PULLDOWN_DISABLE,          \
        .intr_type = GPIO_INTR_DISABLE                  \
    }

#define GPIO_CONFIG_MOTORS(pin1, pin2, pin3)            \
    {                                                   \
        .pin_bit_mask = (1ULL << (pin1))|               \
                        (1ULL << (pin2))|               \
                        (1ULL << (pin3)),               \
        .mode = GPIO_MODE_OUTPUT,                       \
        .pull_up_en = GPIO_PULLUP_DISABLE,              \
        .pull_down_en = GPIO_PULLDOWN_DISABLE,          \
        .intr_type = GPIO_INTR_DISABLE                  \
    }

#define I2C_SDA GPIO_NUM_21
#define I2C_SCL GPIO_NUM_22

i2c_master_bus_handle_t bus_handle;

void i2c_init(void)
{
    i2c_master_bus_config_t i2c_conf = {
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .i2c_port = 0,
        .sda_io_num = I2C_SDA,
        .scl_io_num = I2C_SCL,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = false
    };

    ESP_ERROR_CHECK(i2c_new_master_bus(&i2c_conf, &bus_handle));
}

#define MPU6050_ADDR 0x68

i2c_master_dev_handle_t mpu_handle;

void mpu6050_init(void)
{
    i2c_device_config_t mpu_conf = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = MPU6050_ADDR,
        .scl_speed_hz = 100000
    };

    ESP_ERROR_CHECK(
        i2c_master_bus_add_device(bus_handle, &mpu_conf, &mpu_handle)
    );
}

void app_main(void)
{
    bt_spp_acceptor_init();
    gpio_config_t photosensor_conf = GPIO_CONFIG_PHOTOSENSOR(GPIO_NUM_34,
                                                             GPIO_NUM_35,
                                                             GPIO_NUM_36,
                                                             GPIO_NUM_39);
    gpio_config_t motor_conf = GPIO_CONFIG_MOTORS(GPIO_NUM_25,
                                                  GPIO_NUM_26,
                                                  GPIO_NUM_27);
    gpio_config(&photosensor_conf);
    gpio_config(&motor_conf);
    gpio_set_level(GPIO_NUM_25, 0);
    gpio_set_level(GPIO_NUM_26, 0);
    gpio_set_level(GPIO_NUM_27, 0);
 
    bt_spp_acceptor_init();
    i2c_init();
    mpu6050_init();

    while (1)
    {
        // Glavna logika stabilizatora
    }
}