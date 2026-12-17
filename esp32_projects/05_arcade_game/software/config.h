#pragma once

/*
 * All pins, sizes and timing parameters in one place.
 * Raspberry Pi 2, Waveshare 3.5inch RPi LCD (A), Funduino joystick shield.
 */

/* ---------- Display ---------- */
#define FB_DEVICE        "/dev/fb1"     /* the LCD; /dev/fb0 is HDMI */

/* ---------- Buttons ----------
 * BCM GPIO numbers on /dev/gpiochip0. The LCD covers header pins 1-26, so everything goes to
 * pins 27-40. The shield buttons pull to GND when pressed: 0 = pressed.
 */
#define GPIO_CHIP        "/dev/gpiochip0"
#define GPIO_BTN_A       5      /* header pin 29 <- shield D2 */
#define GPIO_BTN_B       6      /* header pin 31 <- shield D3 */
#define GPIO_BTN_C       13     /* header pin 33 <- shield D4 */
#define GPIO_BTN_D       19     /* header pin 35 <- shield D5 */
#define GPIO_BTN_E       26     /* header pin 37 <- shield D6 */
#define GPIO_BTN_F       21     /* header pin 40 <- shield D7 */

/*
 * The 3.3 V pins of the header (1 and 17) are under the LCD. If you cannot reach one of them,
 * this GPIO is driven high and powers the shield instead (it needs only a few mA).
 * Set it to -1 if the shield gets its 3.3 V from pin 1 or 17.
 */
#define GPIO_SHIELD_POWER 20    /* header pin 38 -> shield 3V3 */

/* ---------- Game ---------- */
#define HOLES            4      /* buttons A-D, one hole each */
#define GAME_SECONDS     60
#define MOLE_UP_START_MS 1200   /* how long a mole stays up at the start... */
#define MOLE_UP_END_MS   450    /* ...and at the end of the game */
#define MOLE_GAP_MIN_MS  300    /* random pause between two moles */
#define MOLE_GAP_MAX_MS  1000
#define FLASH_MS         150    /* how long a hit or a wrong press is shown */
#define SCORE_HIT        10     /* plus a bonus for a fast hit */
#define SCORE_WRONG      5      /* taken away for a press on an empty hole */

/* ---------- Main loop (naive version) ---------- */
#define LOOP_MS          50
