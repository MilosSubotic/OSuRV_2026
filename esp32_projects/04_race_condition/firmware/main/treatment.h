#pragma once

#include <stdbool.h>
#include <stdint.h>

/*
 * The treatment data shared by all tasks.
 *
 * In this starting version they are plain global variables, read and written by several tasks
 * without any protection. That is the Therac-25 design, and it is on purpose: first reproduce
 * the bug, then fix it.
 */

typedef enum { MODE_E = 0, MODE_X = 1 } mode_t_;   /* electron / X-ray */

typedef enum {
    STATE_EDIT,       /* operator is entering mode and dose */
    STATE_SETUP,      /* turntable is moving */
    STATE_READY,      /* setup finished, waiting for "beam on" */
    STATE_BEAM,       /* beam is on */
} machine_state_t;

typedef enum { CURRENT_LOW = 0, CURRENT_HIGH = 1 } beam_current_t;

extern volatile mode_t_         g_mode;          /* what the operator selected (and the display shows) */
extern volatile int             g_dose;
extern volatile machine_state_t g_state;
extern volatile beam_current_t  g_beam_current;  /* set by setup_task: HIGH for X-ray, LOW for electrons */

const char *mode_name(mode_t_ m);
const char *state_name(machine_state_t s);
int table_deg_for(mode_t_ m);
