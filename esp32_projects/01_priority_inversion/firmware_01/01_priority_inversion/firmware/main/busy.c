#include "busy.h"

#include "esp_timer.h"

void busy_wait_ms(uint32_t ms)
{
    const int64_t end = esp_timer_get_time() + (int64_t)ms * 1000;
    while (esp_timer_get_time() < end) {
        /* spin */
    }
}
