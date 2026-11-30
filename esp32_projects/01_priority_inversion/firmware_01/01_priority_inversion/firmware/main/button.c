#include "button.h"

#include "driver/gpio.h"
#include "esp_attr.h"
#include "config.h"

static TaskHandle_t s_ui_task;

static void IRAM_ATTR button_isr(void *arg)
{
    (void)arg;
    /* TODO: signal task_ui. Nothing else belongs here: no printf, no
     * blocking calls, no display. */
}

void button_init(TaskHandle_t ui_task)
{
    s_ui_task = ui_task;

    const gpio_config_t cfg = {
        .pin_bit_mask = 1ULL << PIN_BUTTON,
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,     /* IO35 has none, use an external 10 k */
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_NEGEDGE,
    };
    ESP_ERROR_CHECK(gpio_config(&cfg));
    ESP_ERROR_CHECK(gpio_install_isr_service(0));
    ESP_ERROR_CHECK(gpio_isr_handler_add(PIN_BUTTON, button_isr, NULL));
}
