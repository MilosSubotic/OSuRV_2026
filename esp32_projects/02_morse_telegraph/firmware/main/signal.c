#include "signal.h"

#include "driver/gpio.h"
#include "driver/ledc.h"
#include "config.h"

static const int LEVEL_PINS[LEVEL_COUNT] = {
    PIN_LED_DISTRESS, PIN_LED_SAFETY, PIN_LED_PASSENGER,
};

void signal_init(void)
{
    const gpio_config_t cfg = {
        .pin_bit_mask = (1ULL << PIN_LAMP) | (1ULL << PIN_LED_DISTRESS) |
                        (1ULL << PIN_LED_SAFETY) | (1ULL << PIN_LED_PASSENGER),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    ESP_ERROR_CHECK(gpio_config(&cfg));
    gpio_set_level(PIN_LAMP, 0);
    for (int i = 0; i < LEVEL_COUNT; i++) gpio_set_level(LEVEL_PINS[i], 0);

#if BUZZER_ENABLED
    const ledc_timer_config_t timer = {
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .duty_resolution = LEDC_TIMER_10_BIT,
        .timer_num = LEDC_TIMER_0,
        .freq_hz = BUZZER_FREQ_HZ,
        .clk_cfg = LEDC_AUTO_CLK,
    };
    ESP_ERROR_CHECK(ledc_timer_config(&timer));
    const ledc_channel_config_t ch = {
        .gpio_num = PIN_BUZZER,
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .channel = LEDC_CHANNEL_0,
        .timer_sel = LEDC_TIMER_0,
        .duty = 0,
    };
    ESP_ERROR_CHECK(ledc_channel_config(&ch));
#endif
}

static void tone(bool on)
{
#if BUZZER_ENABLED
    ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, on ? 512 : 0);   /* 50 % */
    ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);
#else
    (void)on;
#endif
}

void signal_on(void)
{
    gpio_set_level(PIN_LAMP, 1);
    tone(true);
}

void signal_off(void)
{
    gpio_set_level(PIN_LAMP, 0);
    tone(false);
}

void signal_level(level_t level, bool on)
{
    if (level < LEVEL_COUNT) gpio_set_level(LEVEL_PINS[level], on);
}
