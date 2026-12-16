#include "display.h"

#include <math.h>
#include <stdio.h>
#include "oled.h"

#define PX_PER_DEG 1.0f

void display_draw(const attitude_t *a, bool radar_on, bool alarm_1202, unsigned missed)
{
    char line[24];
    oled_clear();

    /* horizon: moves down when the nose goes up, tilts with the roll */
    const float cy = 32 + a->pitch * PX_PER_DEG;
    const float k = tanf(-a->roll * 0.0174533f);
    for (int w = 0; w < 2; w++)
        oled_line(0, (int)(cy - 64 * k) + w, 127, (int)(cy + 64 * k) + w);

    /* the aircraft symbol, fixed in the middle */
    oled_line(44, 32, 58, 32);  oled_line(58, 32, 64, 38);
    oled_line(64, 38, 70, 32);  oled_line(70, 32, 84, 32);

    snprintf(line, sizeof line, "P%4d R%4d", (int)lroundf(a->pitch), (int)lroundf(a->roll));
    oled_text(0, 0, line, 1);
    snprintf(line, sizeof line, "MISS %u", missed);
    oled_text(0, 56, line, 1);
    oled_text(80, 56, radar_on ? "RADAR" : "     ", 1);

    if (alarm_1202) oled_text(76, 0, "1202", 2);
}
