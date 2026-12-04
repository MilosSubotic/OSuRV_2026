# Titanic radio room: starting code

This is the starting point for the Titanic radio project. It builds and runs as
is, but the interesting parts are left for you. Look for `TODO`.

The hardware is the same board as project 01 (see `hardware/wiring.svg`):

| Part | Pin | Here it is |
|---|---|---|
| Mode button | IO35 | the telegraph key |
| red LED | IO33 | the transmitter lamp |
| green LED | IO2 | sending a DISTRESS message |
| yellow LED | IO4 | sending a SAFETY message |
| blue LED | IO32 | sending a PASSENGER telegram |
| OLED | IO14 (SDA), IO15 (SCL) | the display |
| buzzer (optional) | IO5 | the tone, set `BUZZER_ENABLED` in `config.h` |

## Build and flash

Tested with ESP-IDF v6.1.1.

```bash
source ~/.espressif/tools/activate_idf_v6.1.1.sh   # once per terminal
cd firmware
idf.py set-target esp32                            # only the first time
idf.py build
```

1. Hold IO0, press and release EN, release IO0.
2. `idf.py -p /dev/ttyUSB0 flash monitor`
3. When flashing is done, press EN to start the program.

Exit the monitor with `Ctrl+]`.

## What it does now

- traffic_task adds a passenger telegram every 2-6 seconds.
- tx_task sends them one by one in Morse code: the red lamp blinks, the blue
  LED is on.
- display_task prints one line every second: the received text, how many
  messages wait at each level, and what is being sent.
- The key does nothing yet.

## Files

| File | What is in it | Yours to change |
|---|---|---|
| `config.h` | pins, Morse timing, priorities | if needed |
| `morse.c` | Morse table, encode and decode | no |
| `signal.c` | lamp, buzzer, level LEDs | no |
| `display.c` | the display, prints to serial for now | yes, for the OLED |
| `key.c` | telegraph key interrupt | **yes** |
| `outbox.c` | the three levels of outgoing messages | **yes** |
| `status.c` | state shared with the display | **yes** |
| `tasks.c` | key_task, tx_task, traffic_task, display_task, net_task | **yes** |
| `main.c` | starts everything | no |

## Checklist

- [ ] the key interrupt only records the time and passes it on through a queue
- [ ] key_task recognizes dots, dashes, letters and words, the text appears on the display
- [ ] a long press sends SOS
- [ ] outgoing messages are always taken from the most important level that is not empty
- [ ] a distress message starts within one letter, even during a long passenger telegram
- [ ] the shared state and the counters are protected
- [ ] the real OLED display instead of the serial port
- [ ] two boards exchange messages over Ethernet (higher grade)
