#pragma once

#include <stdbool.h>
#include <stdint.h>

/*
 * The Arduino with the joystick shield, over the USB serial port. Ready to use, nothing to do
 * here. The Arduino runs arduino/whack_pad/whack_pad.ino, which describes what it sends.
 *
 * There are two ways to use it:
 *
 *   1. polling:  pad_poll() takes whatever has arrived so far and tells you which buttons are
 *                down right now. Never blocks.
 *   2. events:   pad_read() blocks until the next event arrives and gives you both times:
 *                when the Arduino saw it (its own clock) and when the Pi received it.
 *                pad_fd() can be used with poll()/select().
 */

enum { BTN_A, BTN_B, BTN_C, BTN_D, BTN_E, BTN_F, BTN_K, BTN_COUNT };

typedef enum { PAD_BUTTON, PAD_JOYSTICK } pad_type_t;

typedef struct {
    pad_type_t type;
    int        button;      /* PAD_BUTTON: BTN_A ... BTN_K */
    bool       pressed;     /* PAD_BUTTON: true = pressed, false = released (bounce included) */
    int        x, y;        /* PAD_JOYSTICK: 0-1023, about 512 in the middle */
    uint32_t   t_us;        /* when the Arduino saw it: Arduino micros(), wraps after ~71 min */
    uint64_t   t_rx_ns;     /* when the Pi received the line: CLOCK_MONOTONIC */
} pad_event_t;

/* Opens the serial port and waits until the Arduino has restarted (up to ~3 s). */
int  pad_open(const char *device);
void pad_close(void);
int  pad_fd(void);

int  pad_poll(bool pressed[BTN_COUNT]);    /* 1. polling: 0 = ok, -1 = the Arduino is gone */
int  pad_read(pad_event_t *ev);            /* 2. events: blocks; 0 = ok, -1 = error */

void pad_joystick(int *x, int *y);         /* last known joystick position */
const char *button_name(int button);
