#include "treatment.h"
#include "config.h"

volatile mode_t_         g_mode = MODE_E;
volatile int             g_dose = DOSE_MIN;
volatile machine_state_t g_state = STATE_EDIT;
volatile beam_current_t  g_beam_current = CURRENT_LOW;

const char *mode_name(mode_t_ m)
{
    return m == MODE_X ? "X-ray" : "electron";
}

const char *state_name(machine_state_t s)
{
    switch (s) {
    case STATE_EDIT:  return "EDIT";
    case STATE_SETUP: return "SETUP";
    case STATE_READY: return "READY";
    case STATE_BEAM:  return "BEAM";
    }
    return "?";
}

int table_deg_for(mode_t_ m)
{
    return m == MODE_X ? TABLE_DEG_X : TABLE_DEG_E;
}
