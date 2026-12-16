#pragma once

#include <stdbool.h>

typedef enum { BTN_MODE = 0, BTN_DOSE, BTN_BEAM, BTN_COUNT } button_t;

/* Configures the three buttons (internal pull-ups) and their interrupts. */
void buttons_init(void);

/* Current state of a button, true = pressed. Used by the polling stand-in in ui_task. */
bool button_is_pressed(button_t b);
