#pragma once

/*
 * The operator's display.
 * For now a stand-in that prints one status line to the serial port. Replace display_show()
 * with a real OLED driver later (pins in config.h). Use it from one task only.
 */

void display_init(void);
void display_show(const char *line);
