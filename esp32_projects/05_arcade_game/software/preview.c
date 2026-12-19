/*
 * Draws a few frames into image files, without the LCD or the buttons. Useful on a PC:
 *     make preview && ./preview      -> preview_idle.ppm, preview_play.ppm, preview_over.ppm
 */

#include <stdio.h>
#include "draw.h"
#include "fb.h"
#include "game.h"

#define MS 1000000ULL

int main(void)
{
    if (fb_open_memory(480, 320) < 0) return 1;
    game_t g = { 0 };
    game_init(&g);

    draw_frame(&g, 0, NULL);
    fb_save_ppm("preview_idle.ppm");

    uint64_t t = 1000 * MS;
    game_start(&g, t);
    for (int i = 0; i < 5; i++) {               /* play a few moles */
        while (g.mole < 0) { t += 10 * MS; game_tick(&g, t); }
        game_press(&g, g.mole, t + 280 * MS);
        t += 280 * MS;
    }
    while (g.mole < 0) { t += 10 * MS; game_tick(&g, t); }
    game_press(&g, (g.mole + 1) % 4, t + 100 * MS);   /* a wrong press */
    t += 300 * MS;
    game_tick(&g, t);
    draw_frame(&g, t, "LOOP 53 MS  MAX 61 MS");
    fb_save_ppm("preview_play.ppm");

    t = g.end_ns + 1;
    game_tick(&g, t);
    draw_frame(&g, t, "LOOP 53 MS  MAX 61 MS");
    fb_save_ppm("preview_over.ppm");

    fb_close();
    puts("preview_idle.ppm preview_play.ppm preview_over.ppm");
    return 0;
}
