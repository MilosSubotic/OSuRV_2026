# Project 1: starting code

This is the starting point for the priority inversion project. It builds and
runs as is, but the interesting parts are left for you. Look for `TODO`.

## Build and flash

Tested with ESP-IDF v6.1.1.

```bash
source ~/.espressif/tools/activate_idf_v6.1.1.sh   # once per terminal
cd firmware
idf.py set-target esp32                            # only the first time
idf.py build
```

The WT32-ETH01 has no USB and no buttons, so flashing is manual:

1. Connect IO0 to GND, briefly connect EN to GND, then release EN.
2. `idf.py -p /dev/ttyUSB0 flash`
3. Disconnect IO0 from GND.
4. `idf.py -p /dev/ttyUSB0 monitor`, then briefly connect EN to GND to start the program.

Exit the monitor with `Ctrl+]`.

## What it does now

- task_L, task_M and task_H run on core 1 and light up their LEDs while they work.
- task_ui prints the statistics of task_H every 2 seconds.
- The display is a stand-in that only takes time (see `display.c`).

## Files

| File | What is in it | Yours to change |
|---|---|---|
| `config.h` | pins, priorities, periods | if needed |
| `trace.h` | `TRACE_ON` / `TRACE_OFF` for the LEDs | no |
| `busy.c` | `busy_wait_ms()`, keeps the CPU busy | no |
| `display.c` | the shared resource | yes, when the OLED arrives |
| `resource.c` | locking in modes A, B and C | **yes** |
| `stats.c` | statistics shared between tasks | **yes** |
| `button.c` | mode button interrupt | **yes** |
| `tasks.c` | task_L, task_M, task_H, task_wdt, task_ui | **yes** |
| `main.c` | starts everything | no |

## Checklist

- [ ] mode A: binary semaphore, priority inversion happens, H misses deadlines
- [ ] mode B: mutex, H stops missing deadlines
- [ ] M starts working every time L is holding the display
- [ ] task_wdt reacts to three missed deadlines in a row
- [ ] the button switches modes, the interrupt routine only signals task_ui
- [ ] the statistics are protected
- [ ] mode C: priority ceiling (higher grade)
- [ ] the real OLED display instead of the stand-in
