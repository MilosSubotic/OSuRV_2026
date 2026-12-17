#pragma once

#include <stdint.h>
#include "game.h"

/*
 * Draws one whole frame into the back buffer: the game on the left half of the screen, the
 * scoreboard on the right. Call fb_present() after it. Ready to use.
 *
 * info: one free line at the bottom of the scoreboard for your own measurements (may be NULL).
 */
void draw_frame(const game_t *g, uint64_t now_ns, const char *info);
