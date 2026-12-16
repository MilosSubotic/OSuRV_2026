# Therac-25: starting code

This is the starting point for the Therac-25 project. It builds and runs as is, and it is the
**naive version**: the tasks share the treatment data through plain global variables, the way
the real machine did. Your job is to reproduce the bug, then fix it. Look for `TODO`.

The hardware is board 2 (ESP32 DevKit), see `hardware/wiring.svg`:

| Part | Here it is |
|---|---|
| button M | mode: electron (E) or X-ray (X) |
| button D | dose: 100, 200, ... 500 |
| button B | confirm the treatment, then press again for beam on |
| servo | the turntable: 30° for electrons, 150° for X-rays (target in the beam) |
| yellow LED | the beam, on for dose × 10 ms |
| blue LED | setup in progress, the turntable is moving (about 8 s) |
| green LED | ready for beam on |
| red LED + buzzer | interlock alarm (yours to write) |
| OLED | the operator's screen, for now printed to the serial port |

## Build and flash

Tested with ESP-IDF v6.1.1.

```bash
source ~/.espressif/tools/activate_idf_v6.1.1.sh   # once per terminal
cd firmware
idf.py set-target esp32                            # only the first time
idf.py build
idf.py -p /dev/ttyUSB0 flash monitor
```

The DevKit enters the download mode by itself. If it stays at `Connecting...`, hold BOOT.
Power the board from the 5 V adapter: the servo needs more current than USB can give.
Exit the monitor with `Ctrl+]`.

## What it does now

1. Choose the mode with M and the dose with D. The serial port shows the state.
2. Press B: setup starts, the blue LED lights up and the turntable moves.
3. When the green LED lights up, press B again: the beam (yellow LED) fires.

Do this slowly and everything is fine. Now press B to confirm X-ray, and while the turntable is
still moving, press M to change to electrons. Then fire. Read what the serial port says.

## Files

| File | What is in it | Yours to change |
|---|---|---|
| `config.h` | pins, timing, priorities | if needed |
| `servo.c` | the turntable | no |
| `outputs.c` | LEDs and buzzer | no |
| `display.c` | the screen, prints to serial for now | yes, for the OLED |
| `buttons.c` | buttons and their interrupt | **yes** |
| `treatment.c` | the shared treatment data | **yes** |
| `tasks.c` | ui, setup, beam, interlock and display tasks | **yes** |
| `main.c` | starts everything | no |

## Checklist

- [ ] reproduce the bug on demand and record it (serial log, logic analyzer or video)
- [ ] explain exactly which interleaving of the tasks causes it
- [ ] the buttons work through interrupts, the ISR only signals ui_task
- [ ] shared treatment data is never accessed without protection
- [ ] a change made by the operator is never missed by setup_task
- [ ] interlock_task checks the real turntable position and stops an unsafe beam
- [ ] the real OLED display instead of the serial port (higher grade)
