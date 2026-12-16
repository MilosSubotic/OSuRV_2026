/*
 * Project: Titanic radio room (Morse telegraph with message priorities)
 *
 * Starting point for the project. It builds and runs as is: the passengers
 * fill the outbox with telegrams, tx_task sends them in Morse code with the
 * red lamp, and the display (for now the serial port) shows the state every
 * second. The interesting parts are marked with TODO.
 *
 *   config.h     pins, Morse timing, priorities
 *   morse.c      Morse table: encode and decode            (ready)
 *   signal.c     lamp, buzzer and level LEDs               (ready)
 *   display.c    the display (prints to serial for now)
 *   key.c        telegraph key interrupt                   <- TODO
 *   outbox.c     the three levels of outgoing messages     <- TODO
 *   status.c     state shared with the display             <- TODO
 *   tasks.c      key, tx, traffic, display and net tasks   <- TODO
 */

#include "config.h"
#include "display.h"
#include "key.h"
#include "outbox.h"
#include "signal.h"
#include "status.h"
#include "tasks.h"

void app_main(void)
{
    signal_init();
    display_init();
    outbox_init();
    status_init();
    key_init();

    tasks_start();
}
