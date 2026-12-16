#pragma once

/*
 * All pins, priorities and timing parameters in one place.
 * Board 2 (ESP32 DevKit), see hardware/wiring.svg.
 */

/* ---------- Pins ---------- */
#define PIN_BTN_MODE     18   /* M: switch mode E <-> X          (pressed = 0, internal pull-up) */
#define PIN_BTN_DOSE     19   /* D: next dose                    (pressed = 0, internal pull-up) */
#define PIN_BTN_BEAM     4    /* B: confirm treatment / beam on  (pressed = 0, internal pull-up) */

#define PIN_LED_ALARM    13   /* red:    interlock alarm */
#define PIN_LED_READY    27   /* green:  setup finished, machine ready */
#define PIN_LED_BEAM     25   /* yellow: the beam */
#define PIN_LED_SETUP    32   /* blue:   setup in progress (turntable moving) */

#define PIN_BUZZER       23
#define PIN_SERVO        16
#define PIN_OLED_SDA     21
#define PIN_OLED_SCL     22

/* ---------- Turntable (servo) ---------- */
#define TABLE_DEG_E      30     /* position for electron mode: no target in the beam */
#define TABLE_DEG_X      150    /* position for X-ray mode: target and flattener in the beam */
#define TABLE_STEP_MS    66     /* one degree every 66 ms: a full move takes about 8 s, like the real machine */

/* ---------- Dose ---------- */
#define DOSE_MIN         100
#define DOSE_MAX         500
#define DOSE_STEP        100
#define BEAM_MS_PER_UNIT 10     /* the beam LED stays on DOSE * 10 ms */

/* ---------- Buttons ---------- */
#define BTN_DEBOUNCE_MS  30
#define BTN_POLL_MS      20     /* only used by the polling stand-in in ui_task */

#define DISPLAY_PERIOD_MS 500

/* ---------- Priorities ---------- */
#define PRIO_INTERLOCK   6      /* highest */
#define PRIO_SETUP       5
#define PRIO_BEAM        5
#define PRIO_UI          3
#define PRIO_DISPLAY     2

#define STACK_SIZE       4096
