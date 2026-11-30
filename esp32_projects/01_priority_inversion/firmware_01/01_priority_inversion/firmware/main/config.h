#pragma once

/*
 * All pins, priorities and timing parameters in one place.
 * Change them here, not inside the tasks.
 */

/* ---------- Pins ---------- */
/* Pins 0, 16, 18, 19, 21, 22, 23, 25, 26 and 27 are used by Ethernet on the
 * WT32-ETH01. Do not use them. */
#define PIN_LED_H      2    /* strapping pin: LED to GND, never a pull-up */
#define PIN_LED_M      4
#define PIN_LED_L      32
#define PIN_LED_WDT    33   /* red LED */
#define PIN_BUTTON     35   /* input only, no internal pull-up: external 10 k to 3V3 */

/* ---------- Core and priorities ---------- */
#define CORE_EXPERIMENT   1   /* H, M and L run here */
#define CORE_SUPPORT      0   /* task_wdt and task_ui run here */

#define PRIO_L     2
#define PRIO_M     3
#define PRIO_H     4
#define PRIO_WDT   5
#define PRIO_UI    1

#define STACK_SIZE 4096

/* ---------- Timing ---------- */
#define L_PERIOD_MS        200   /* L redraws the screen every 200 ms */
#define L_HOLD_MS          30    /* redrawing the whole screen takes about 30 ms */

#define M_BUSY_MIN_MS      150   /* M keeps the CPU busy for 150-300 ms */
#define M_BUSY_MAX_MS      300

#define H_PERIOD_MS        100   /* period and deadline of H */
#define H_DEADLINE_MS      100
#define H_HOLD_MS          1     /* writing one line is short */

#define WDT_CHECK_MS       10    /* how often task_wdt looks at H */
#define WDT_MISS_LIMIT     3     /* misses in a row that count as a "reset" */

#define UI_STATS_PERIOD_MS 2000  /* how often task_ui prints statistics */
#define UI_DEBOUNCE_MS     200   /* button presses closer than this are ignored */
