#pragma once

/*
 * All pins, priorities and timing parameters in one place.
 * Change them here, not inside the tasks.
 *
 * The board is the same one as in project 01 (see hardware/wiring.svg).
 */

/* ---------- Pins ---------- */
#define PIN_KEY            35   /* telegraph key: input only, external 10 k pull-up, pressed = 0 */
#define PIN_LAMP           33   /* red LED: the transmitter lamp, blinks the Morse code */
#define PIN_LED_DISTRESS   2    /* on while a distress message is being sent */
#define PIN_LED_SAFETY     4    /* on while a safety message is being sent */
#define PIN_LED_PASSENGER  32   /* on while a passenger telegram is being sent */
#define PIN_OLED_SDA       14
#define PIN_OLED_SCL       15

/* Passive piezo buzzer. Set to 1 once it is soldered to PIN_BUZZER. */
#define BUZZER_ENABLED     0
#define PIN_BUZZER         5
#define BUZZER_FREQ_HZ     700

/* ---------- Morse timing ---------- */
/* Everything is measured in dots. 100 ms per dot is about 12 words per minute. */
#define DOT_MS             100
#define DASH_MS            (3 * DOT_MS)
#define SYMBOL_GAP_MS      (1 * DOT_MS)   /* between dots and dashes of one letter */
#define LETTER_GAP_MS      (3 * DOT_MS)   /* between letters */
#define WORD_GAP_MS        (7 * DOT_MS)   /* between words */

/* ---------- Key ---------- */
#define KEY_QUEUE_LEN      32
#define KEY_DEBOUNCE_MS    15             /* shorter edges are contact bounce */
#define KEY_LONG_PRESS_MS  2000           /* a press this long sends SOS */

/* ---------- Messages ---------- */
#define OUTBOX_LEN         16             /* messages waiting to be sent */
#define MSG_MAX_LEN        48
#define RX_TEXT_LEN        64             /* received text kept for the display */

/* ---------- Passenger traffic ---------- */
#define TRAFFIC_MIN_MS     2000           /* a new telegram every 2-6 s */
#define TRAFFIC_MAX_MS     6000

#define DISPLAY_PERIOD_MS  1000

/* ---------- Cores and priorities ---------- */
#define CORE_RADIO         1              /* key, tx, traffic and display */
#define CORE_NET           0

#define PRIO_KEY           5
#define PRIO_TX            4
#define PRIO_TRAFFIC       2
#define PRIO_DISPLAY       2
#define PRIO_NET           1

#define STACK_SIZE         4096
