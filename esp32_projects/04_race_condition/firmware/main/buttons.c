#include "buttons.h"

#include "driver/gpio.h"
#include "esp_attr.h"
#include "config.h"

static const int PINS[BTN_COUNT] = { PIN_BTN_MODE, PIN_BTN_DOSE, PIN_BTN_BEAM };

static void IRAM_ATTR button_isr(void *arg)
{
    (void)arg;   /* (int)arg is the button_t of the pin that fired */
    /*
     * TODO: the buttons must be handled with interrupts. This routine only signals ui_task
     * (which button, and when). All processing, including debouncing, happens in the task.
     * Until then, ui_task polls the buttons.
     */
}

void buttons_init(void)
{
    gpio_config_t cfg = {
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .intr_type = GPIO_INTR_NEGEDGE,      /* falling edge = press */
    };
    for (int i = 0; i < BTN_COUNT; i++) cfg.pin_bit_mask |= 1ULL << PINS[i];
    ESP_ERROR_CHECK(gpio_config(&cfg));

    ESP_ERROR_CHECK(gpio_install_isr_service(0));
    for (int i = 0; i < BTN_COUNT; i++)
        ESP_ERROR_CHECK(gpio_isr_handler_add(PINS[i], button_isr, (void *)(intptr_t)i));
}

bool button_is_pressed(button_t b)
{
    return gpio_get_level(PINS[b]) == 0;
}
