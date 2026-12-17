#pragma once

/*
 * All pins, sizes and timing parameters in one place.
 * Raspberry Pi 2, Waveshare 3.5inch RPi LCD (A), Arduino Uno with the Funduino joystick shield.
 */

/* ---------- Display ---------- */
#define FB_DEVICE        "/dev/fb0"     /* see README: fb0 if fbcp copies it to the LCD, else fb1 */

/* ---------- Arduino with the joystick shield ---------- */
#define PAD_DEVICE       "/dev/ttyACM0" /* some Arduino clones show up as /dev/ttyUSB0 */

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
