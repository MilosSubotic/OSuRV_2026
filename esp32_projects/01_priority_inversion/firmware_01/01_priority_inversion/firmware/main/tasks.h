#pragma once

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

/* Creates all five tasks. Called once from app_main. */
void tasks_start(void);

/* Handle of task_ui, needed by the button interrupt routine. */
TaskHandle_t tasks_ui_handle(void);
