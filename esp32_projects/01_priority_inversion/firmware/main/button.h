#pragma once

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

/*
 * Mode button. Pressing it pulls the pin to GND (falling edge).
 * The interrupt routine must only signal task_ui. All processing, including
 * debouncing, happens in the task.
 */
void button_init(TaskHandle_t ui_task);
