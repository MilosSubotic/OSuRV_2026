#pragma once

/*
 * The turntable. Ready to use, nothing to do here.
 * servo_get_deg() returns the position the servo was last commanded to: that is the real state
 * of the machine, independent of what any task or the display believes.
 */

void servo_init(void);
void servo_set_deg(int deg);     /* jumps directly; setup_task moves it one degree at a time */
int  servo_get_deg(void);
