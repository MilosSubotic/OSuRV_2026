#include "key.h"

#include "driver/gpio.h"
#include "esp_attr.h"
#include "esp_timer.h"
#include "config.h"

static QueueHandle_t s_queue;

static void IRAM_ATTR key_isr(void *arg)
{
    (void)arg;
    /*
     * TODO: record the time and the new state of the key (the pin reads 0
     * while the key is pressed) and pass them to key_task through s_queue.
     * Nothing else belongs here: no decoding, no printf, no display.
     */
}

void key_init(void)
{
    s_queue = xQueueCreate(KEY_QUEUE_LEN, sizeof(key_event_t));
    configASSERT(s_queue);

    const gpio_config_t cfg = {
        .pin_bit_mask = 1ULL << PIN_KEY,
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,     /* IO35 has none, use an external 10 k */
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_ANYEDGE,        /* both press and release */
    };
    ESP_ERROR_CHECK(gpio_config(&cfg));
    ESP_ERROR_CHECK(gpio_install_isr_service(0));
    ESP_ERROR_CHECK(gpio_isr_handler_add(PIN_KEY, key_isr, NULL));
}

QueueHandle_t key_queue(void)
{
    return s_queue;
}
