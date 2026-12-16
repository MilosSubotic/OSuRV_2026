/*
 * Project: Therac-25 (race condition)
 *
 * Starting point. It builds and runs as is, and it is the NAIVE version: the tasks share the
 * treatment data through plain global variables. Operate it slowly and it works. Change the
 * mode while the turntable is still moving and it fires the wrong beam.
 *
 *   config.h      pins, timing, priorities
 *   servo.c       the turntable                        (ready)
 *   outputs.c     LEDs and buzzer                       (ready)
 *   display.c     the operator's screen (serial for now)
 *   buttons.c     buttons and their interrupt           <- TODO
 *   treatment.c   the shared treatment data             <- fix
 *   tasks.c       ui, setup, beam, interlock, display   <- fix / TODO
 *
 * Buttons: M = mode E/X, D = dose, B = confirm the treatment, then B again = beam on.
 */

#include "buttons.h"
#include "display.h"
#include "outputs.h"
#include "servo.h"
#include "tasks.h"

void app_main(void)
{
    outputs_init();
    servo_init();
    display_init();
    buttons_init();
    tasks_start();
}
