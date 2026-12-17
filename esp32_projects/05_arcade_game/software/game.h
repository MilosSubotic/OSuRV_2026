#pragma once

#include <stdbool.h>
#include <stdint.h>

/*
 * The game rules. Ready to use, nothing to do here.
 *
 * The game knows nothing about threads, buttons or the screen. Every function gets the time it
 * should use, in ns of CLOCK_MONOTONIC. How precise the game is depends only on how precise the
 * times you give it are.
 */

typedef enum { GAME_IDLE, GAME_PLAYING, GAME_OVER } game_state_t;

typedef struct {
    game_state_t state;
    uint64_t start_ns, end_ns;

    int      mole;                  /* hole with a mole up, -1 = none */
    uint64_t mole_up_ns, mole_down_ns;
    int      last_mole;             /* the previous mole, to judge late-processed presses */
    uint64_t last_up_ns, last_down_ns;
    uint64_t next_mole_ns;

    int      flash_hole;            /* last press, shown for FLASH_MS */
    bool     flash_hit;
    uint64_t flash_until_ns;

    int      score, hits, escaped, wrong;
    int      last_ms, best_ms;      /* reaction times */
    int64_t  sum_ms;
    int      high_score;
    unsigned seed;
} game_t;

void game_init(game_t *g);
void game_start(game_t *g, uint64_t now_ns);

/* Moves moles up and down and ends the game. Call it often (every few ms). */
void game_tick(game_t *g, uint64_t now_ns);

/* A press on a hole. t_press_ns is WHEN the button was pressed, not when you noticed it. */
void game_press(game_t *g, int hole, uint64_t t_press_ns);

int  game_seconds_left(const game_t *g, uint64_t now_ns);
int  game_avg_ms(const game_t *g);
