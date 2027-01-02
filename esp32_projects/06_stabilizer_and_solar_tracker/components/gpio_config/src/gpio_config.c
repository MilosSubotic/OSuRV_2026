#include "gpio_config.h"
#include "config.h"
#include "driver/gpio.h"
#include "driver/ledc.h"

void gpio_motors()
{
    ledc_timer_config_t timer_conf = {
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .duty_resolution = LEDC_TIMER_16_BIT,
        .timer_num = LEDC_TIMER_0,
        .freq_hz = 50,
        .clk_cfg = LEDC_AUTO_CLK
    };

    ledc_timer_config(&timer_conf);
    ledc_channel_config_t channel_0_conf = {
        .gpio_num = MOTOR_1_PIN,           // Fizički GPIO pin
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .channel = LEDC_CHANNEL_0,         // LEDC kanal
        .timer_sel = LEDC_TIMER_0,
        .duty = 4751,
        .hpoint = 0
    };

    ledc_channel_config_t channel_1_conf = {
        .gpio_num = MOTOR_2_PIN,           // Fizički GPIO pin
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .channel = LEDC_CHANNEL_1,         // LEDC kanal
        .timer_sel = LEDC_TIMER_0,
        .duty = 4751,
        .hpoint = 0
    };

    ledc_channel_config_t channel_2_conf = {
        .gpio_num = MOTOR_3_PIN,           // Fizički GPIO pin
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .channel = LEDC_CHANNEL_2,         // LEDC kanal
        .timer_sel = LEDC_TIMER_0,
        .duty = 4751,
        .hpoint = 0
    };
    
    ledc_channel_config(&channel_0_conf);
    ledc_channel_config(&channel_1_conf);
    ledc_channel_config(&channel_2_conf);
}

void gpio_photosensor()
{
    gpio_config_t photosensor_conf = GPIO_CONFIG_PHOTOSENSOR(PHOTOSENSOR_1_PIN,
                                                             PHOTOSENSOR_2_PIN,
                                                             PHOTOSENSOR_3_PIN,
                                                             PHOTOSENSOR_4_PIN);
    gpio_config(&photosensor_conf);
}