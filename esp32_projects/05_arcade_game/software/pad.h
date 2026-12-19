#pragma once

#include <stdbool.h>
#include <stdint.h>

/*
 * The joystick shield, as the Raspberry Pi sees it. Ready to use, nothing to do here.
 *
 * The chain from a button to this program:
 *   button -> Arduino -> USB serial, 9600 baud -> ardino_kontroler.py (Python)
 *          -> virtual keyboard "Arduino2RetroPie Virtual Keyboard" (Linux uinput) -> here
 *
 * The Python bridge turns the buttons into keys: A=Z B=X C=A D=S E=Q F=W, joystick = arrows,
 * joystick press = Enter. For a button it sends a short tap: press, and the release 20 ms later,
 * whatever the real button does.
 *
 * There are two ways to use it:
 *
 *   1. polling:  pad_poll() tells you which buttons were pressed since the last call.
 *                Never blocks.
 *   2. events:   pad_read() blocks until the next key event and gives you its kernel
 *                timestamp (CLOCK_MONOTONIC). pad_fd() can be used with poll()/select().
 *
 * While the program runs, it has the virtual keyboard to itself (the console does not see it).
 */

enum { PAD_A, PAD_B, PAD_C, PAD_D, PAD_E, PAD_F, PAD_K, PAD_UP, PAD_DOWN, PAD_LEFT, PAD_RIGHT,
       PAD_COUNT };

typedef struct {
    int      button;      /* PAD_A ... PAD_RIGHT */
    bool     pressed;     /* true = press, false = release */
    uint64_t t_ns;        /* kernel timestamp of the event, CLOCK_MONOTONIC */
} pad_event_t;

/* device: an event device such as /dev/input/event4, or NULL to find the virtual keyboard
 * by its name. Any keyboard works too: the same keys (Z X A S Q W, arrows) do the same. */
int  pad_open(const char *device);
void pad_close(void);
int  pad_fd(void);

int  pad_poll(bool pressed_since_last[PAD_COUNT]);   /* 1. polling: 0 = ok, -1 = error */
int  pad_read(pad_event_t *ev);                      /* 2. events: blocks; 0 = ok, -1 = error */

const char *button_name(int button);
