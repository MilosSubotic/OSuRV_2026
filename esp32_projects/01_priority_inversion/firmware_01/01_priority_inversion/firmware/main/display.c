#include "display.h"

#include "busy.h"
#include "config.h"

void display_init(void)
{
    /* TODO (when the display arrives): initialize I2C and the display driver.
     * OLED SDA and SCL go to two free pins; add them to config.h. */
}

void display_draw_screen(void)
{
    /* TODO (when the display arrives): draw the whole screen for real.
     * Until then, only spend the time a full redraw would take. */
    busy_wait_ms(L_HOLD_MS);
}

void display_write_line(const char *text)
{
    (void)text;
    /* TODO (when the display arrives): write the line for real. */
    busy_wait_ms(H_HOLD_MS);
}
