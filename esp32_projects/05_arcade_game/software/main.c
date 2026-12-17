/*
 * Project 5: Whack-a-Mole on the Raspberry Pi
 *
 * Starting point. It builds and runs as is, and the game is playable. It is written the naive
 * way, as one loop that does everything in turn:
 *
 *     read the buttons -> update the game -> draw the whole screen -> sleep 50 ms -> again
 *
 *   config.h      pins, sizes, timing
 *   pad.c         the Arduino with the shield over USB: polling AND timestamped events (ready)
 *   fb.c          the LCD framebuffer and drawing                                   (ready)
 *   game.c        the rules                                                         (ready)
 *   draw.c        game on the left, scoreboard on the right                         (ready)
 *   main.c        this loop                                                         <- yours
 *
 * Buttons: A-D hit the holes, E starts a new game. F, K and the joystick are free for your
 * additions.
 * Run: ./whack  [framebuffer]  [serial port]      e.g. ./whack /dev/fb1 /dev/ttyUSB0
 * Stop with Ctrl+C.
 */

#include <signal.h>
#include <stdio.h>
#include <time.h>
#include <unistd.h>

#include "pad.h"
#include "config.h"
#include "draw.h"
#include "fb.h"
#include "game.h"

static volatile sig_atomic_t s_stop;

static void on_signal(int sig)
{
    (void)sig;
    s_stop = 1;
}

static uint64_t now_ns(void)
{
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (uint64_t)t.tv_sec * 1000000000ULL + (uint64_t)t.tv_nsec;
}

int main(int argc, char **argv)
{
    signal(SIGINT, on_signal);
    signal(SIGTERM, on_signal);

    if (fb_open(argc > 1 ? argv[1] : FB_DEVICE) < 0) return 1;
    if (pad_open(argc > 2 ? argv[2] : PAD_DEVICE) < 0) return 1;

    game_t game = { 0 };
    game_init(&game);

    bool was[BTN_COUNT] = { false };
    uint64_t last_loop = now_ns();
    int loop_ms = 0, loop_max_ms = 0;
    char info[40];

    while (!s_stop) {
        const uint64_t now = now_ns();

        /* how long one pass through the loop really takes */
        loop_ms = (int)((now - last_loop) / 1000000);
        if (loop_ms > loop_max_ms) loop_max_ms = loop_ms;
        last_loop = now;

        /*
         * TODO: the buttons are only looked at once per loop. A press is noticed up to a whole
         * loop late, so the reaction time is wrong, and a quick tap between two looks can be
         * lost. The Arduino tells you exactly when each press happened; this loop ignores it.
         */
        bool is[BTN_COUNT];
        if (pad_poll(is) < 0) break;
        for (int b = 0; b < BTN_COUNT; b++) {
            if (is[b] && !was[b]) {
                if (b == BTN_E) game_start(&game, now);
                else if (b < HOLES) game_press(&game, b, now);   /* "now" is not when it was pressed */
            }
            was[b] = is[b];
        }

        game_tick(&game, now);

        snprintf(info, sizeof info, "LOOP %d MS  MAX %d MS", loop_ms, loop_max_ms);
        draw_frame(&game, now, info);
        fb_present();

        /* TODO: the period is 50 ms plus however long the work above took, and it drifts. */
        usleep(LOOP_MS * 1000);
    }

    gfx_clear(RGB(0, 0, 0));
    fb_present();
    pad_close();
    fb_close();
    return 0;
}
