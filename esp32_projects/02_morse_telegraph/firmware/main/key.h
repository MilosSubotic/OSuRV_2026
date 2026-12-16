#pragma once

#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

/* One edge of the telegraph key, as seen by the interrupt routine. */
typedef struct {
    int64_t time_us;   /* esp_timer_get_time() at the edge */
    int     pressed;   /* 1 = key went down, 0 = key went up */
} key_event_t;

/* Configures the key pin and its interrupt (both edges) and creates the queue. */
void key_init(void);

/* The queue the interrupt routine fills with key_event_t. Read by key_task. */
QueueHandle_t key_queue(void);
