#include "driver/gpio.h"
#include "bt_spp_acceptor.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/ledc.h"

#include "config.h"
#include "gpio_config.h"
#include "gyroscope.h"

void app_main(void)
{
    bt_spp_acceptor_init();
    gpio_motors();
    gpio_photosensor();
    i2c_init();
    mpu6050_init();

    while (1)
    {
        vTaskDelay(pdMS_TO_TICKS(10));
      /*  // 0* - 500 us
        ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_2, 1638);
        ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_2);
        vTaskDelay(pdMS_TO_TICKS(2000));

        // 90* - 1450 us
        ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_2, 4751);
        ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_2);
        vTaskDelay(pdMS_TO_TICKS(2000));

        // 180* - 2400 us
        ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_2, 7864);
        ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_2);
        vTaskDelay(pdMS_TO_TICKS(2000));
        */
    }
}