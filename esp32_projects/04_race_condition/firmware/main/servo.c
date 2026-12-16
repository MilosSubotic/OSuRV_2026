#include "servo.h"

#include "driver/ledc.h"
#include "config.h"

static volatile int s_deg;

void servo_init(void)
{
    const ledc_timer_config_t t = {
        .speed_mode = LEDC_LOW_SPEED_MODE, .duty_resolution = LEDC_TIMER_14_BIT,
        .timer_num = LEDC_TIMER_1, .freq_hz = 50, .clk_cfg = LEDC_AUTO_CLK,
    };
    ESP_ERROR_CHECK(ledc_timer_config(&t));
    const ledc_channel_config_t c = {
        .gpio_num = PIN_SERVO, .speed_mode = LEDC_LOW_SPEED_MODE,
        .channel = LEDC_CHANNEL_1, .timer_sel = LEDC_TIMER_1, .duty = 0,
    };
    ESP_ERROR_CHECK(ledc_channel_config(&c));
    servo_set_deg(TABLE_DEG_E);
}

void servo_set_deg(int deg)
{
    if (deg < 0) deg = 0;
    if (deg > 180) deg = 180;
    s_deg = deg;
    /* 1000 us = 0 degrees, 2000 us = 180 degrees, period 20 000 us, 14-bit duty */
    const uint32_t us = 1000 + (uint32_t)deg * 1000 / 180;
    ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_1, us * 16384 / 20000);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_1);
}

int servo_get_deg(void)
{
    return s_deg;
}
