#include "outputs.h"

#include "driver/gpio.h"
#include "driver/ledc.h"
#include "config.h"

void outputs_init(void)
{
    const gpio_config_t cfg = {
        .pin_bit_mask = (1ULL << PIN_LED_ALARM) | (1ULL << PIN_LED_READY) |
                        (1ULL << PIN_LED_BEAM) | (1ULL << PIN_LED_SETUP),
        .mode = GPIO_MODE_OUTPUT,
    };
    ESP_ERROR_CHECK(gpio_config(&cfg));

    const ledc_timer_config_t t = {
        .speed_mode = LEDC_LOW_SPEED_MODE, .duty_resolution = LEDC_TIMER_10_BIT,
        .timer_num = LEDC_TIMER_0, .freq_hz = 2700, .clk_cfg = LEDC_AUTO_CLK,
    };
    ESP_ERROR_CHECK(ledc_timer_config(&t));
    const ledc_channel_config_t c = {
        .gpio_num = PIN_BUZZER, .speed_mode = LEDC_LOW_SPEED_MODE,
        .channel = LEDC_CHANNEL_0, .timer_sel = LEDC_TIMER_0, .duty = 0,
    };
    ESP_ERROR_CHECK(ledc_channel_config(&c));
}

void led_alarm(bool on) { gpio_set_level(PIN_LED_ALARM, on); }
void led_ready(bool on) { gpio_set_level(PIN_LED_READY, on); }
void led_beam(bool on)  { gpio_set_level(PIN_LED_BEAM, on); }
void led_setup(bool on) { gpio_set_level(PIN_LED_SETUP, on); }

void buzzer(bool on)
{
    ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, on ? 512 : 0);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);
}
