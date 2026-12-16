#include "tasks.h"

#include <stdio.h>
#include <string.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_timer.h"

#include "buttons.h"
#include "config.h"
#include "display.h"
#include "outputs.h"
#include "servo.h"
#include "treatment.h"

/*
 * This is the NAIVE version, written the way the Therac-25 was: the tasks share the treatment
 * data through plain global variables and nobody checks anything. It works as long as the
 * operator is slow. Edit the mode during setup and it does not.
 */

static TaskHandle_t s_setup_task;
static TaskHandle_t s_beam_task;

/* -------------------------------------------------------------------------- */
/* ui_task: the operator                                                      */
/* -------------------------------------------------------------------------- */
static void ui_task(void *arg)
{
    (void)arg;
    bool was_pressed[BTN_COUNT] = { false };
    int64_t last_us[BTN_COUNT] = { 0 };

    for (;;) {
        /*
         * TODO: replace this polling with the button interrupts (see buttons.c). The task then
         * blocks until a button event arrives, and debouncing stays here.
         */
        vTaskDelay(pdMS_TO_TICKS(BTN_POLL_MS));

        for (int b = 0; b < BTN_COUNT; b++) {
            const bool pressed = button_is_pressed(b);
            const int64_t now = esp_timer_get_time();
            const bool edge = pressed && !was_pressed[b] &&
                              (now - last_us[b]) > BTN_DEBOUNCE_MS * 1000;
            was_pressed[b] = pressed;
            if (!edge) continue;
            last_us[b] = now;

            switch (b) {
            case BTN_MODE:
                /* The operator may edit at any time. That is the problem. */
                if (g_state != STATE_BEAM) g_mode = (g_mode == MODE_E) ? MODE_X : MODE_E;
                break;
            case BTN_DOSE:
                if (g_state != STATE_BEAM)
                    g_dose = (g_dose >= DOSE_MAX) ? DOSE_MIN : g_dose + DOSE_STEP;
                break;
            case BTN_BEAM:
                if (g_state == STATE_EDIT) {            /* confirm the treatment */
                    g_state = STATE_SETUP;
                    xTaskNotifyGive(s_setup_task);
                } else if (g_state == STATE_READY) {    /* beam on */
                    xTaskNotifyGive(s_beam_task);
                }
                break;
            }
        }
    }
}

/* -------------------------------------------------------------------------- */
/* setup_task: sets up the machine for the selected mode                      */
/* -------------------------------------------------------------------------- */
static void setup_task(void *arg)
{
    (void)arg;

    for (;;) {
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
        led_ready(false);
        led_setup(true);

        /* The beam current is set at the start of the setup (the bending magnets)... */
        g_beam_current = (g_mode == MODE_X) ? CURRENT_HIGH : CURRENT_LOW;

        /* ...and the turntable follows the mode while it moves, about 8 s for a full turn. */
        while (servo_get_deg() != table_deg_for(g_mode)) {
            const int target = table_deg_for(g_mode);
            servo_set_deg(servo_get_deg() + (target > servo_get_deg() ? 1 : -1));
            vTaskDelay(pdMS_TO_TICKS(TABLE_STEP_MS));
        }

        led_setup(false);
        led_ready(true);
        g_state = STATE_READY;
    }
}

/* -------------------------------------------------------------------------- */
/* beam_task: fires the beam                                                  */
/* -------------------------------------------------------------------------- */
static void beam_task(void *arg)
{
    (void)arg;

    for (;;) {
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
        g_state = STATE_BEAM;
        led_ready(false);

        const int table = servo_get_deg();
        printf("BEAM ON: %s mode on screen, %s current, turntable at %d deg, dose %d\n",
               mode_name(g_mode), g_beam_current == CURRENT_HIGH ? "HIGH (X-ray)" : "LOW (electron)",
               table, g_dose);

        /* What happened to the patient. This only reports, it does not protect anyone. */
        if (g_beam_current == CURRENT_HIGH && table != TABLE_DEG_X)
            printf("!!! X-ray current with no target in the beam: massive overdose "
                   "(this is the Therac-25 accident)\n");
        else if (g_beam_current == CURRENT_LOW && table == TABLE_DEG_X)
            printf("!!! electron current into the X-ray target: underdose\n");

        led_beam(true);
        vTaskDelay(pdMS_TO_TICKS(g_dose * BEAM_MS_PER_UNIT));
        led_beam(false);

        g_state = STATE_EDIT;
    }
}

/* -------------------------------------------------------------------------- */
/* interlock_task: the safety net the Therac-25 did not have                  */
/* -------------------------------------------------------------------------- */
static void interlock_task(void *arg)
{
    (void)arg;

    for (;;) {
        /*
         * TODO (not in the first, naive version): check independently, before and during the
         * beam, that the real turntable position (servo_get_deg) matches the beam current.
         * On a mismatch: stop the beam, red LED, buzzer, and do not allow a new beam until the
         * operator resets the machine. Do not trust the other tasks or the display.
         */
        vTaskDelay(portMAX_DELAY);
    }
}

/* -------------------------------------------------------------------------- */
/* display_task: the operator's screen                                        */
/* -------------------------------------------------------------------------- */
static void display_task(void *arg)
{
    (void)arg;
    char line[96], last[96] = "";
    TickType_t wake = xTaskGetTickCount();

    for (;;) {
        snprintf(line, sizeof line, "[%-5s] mode %-8s  dose %3d  | turntable %3d deg",
                 state_name(g_state), mode_name(g_mode), g_dose, servo_get_deg());
        if (strcmp(line, last) != 0) {          /* only print changes */
            display_show(line);
            strcpy(last, line);
        }
        vTaskDelayUntil(&wake, pdMS_TO_TICKS(DISPLAY_PERIOD_MS));
    }
}

/* -------------------------------------------------------------------------- */

void tasks_start(void)
{
    xTaskCreate(interlock_task, "interlock", STACK_SIZE, NULL, PRIO_INTERLOCK, NULL);
    xTaskCreate(setup_task,     "setup",     STACK_SIZE, NULL, PRIO_SETUP,     &s_setup_task);
    xTaskCreate(beam_task,      "beam",      STACK_SIZE, NULL, PRIO_BEAM,      &s_beam_task);
    xTaskCreate(ui_task,        "ui",        STACK_SIZE, NULL, PRIO_UI,        NULL);
    xTaskCreate(display_task,   "display",   STACK_SIZE, NULL, PRIO_DISPLAY,   NULL);
}
