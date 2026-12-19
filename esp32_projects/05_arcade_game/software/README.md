# Whack-a-Mole: starting code

Builds and runs as is on the RetroPie Raspberry Pi. Nothing on the Pi has to be changed.

## Build and run

1. Quit the RetroPie menu: **F4** on the keyboard. The game cannot be seen while the menu runs.
2. Over SSH (or on the Pi's keyboard):

```
cd ~/05_arcade_game/software
make
sudo ./whack
```

Stop it with `Ctrl+C`. Back to RetroPie: type `emulationstation` on the Pi's keyboard, or
`sudo reboot`.

`sudo` is not strictly needed, but without it the text console's cursor can blink over the
game. Real-time priorities will need it anyway.

Buttons: **A-D** hit the holes, **E** starts a new game. **F**, the joystick and its press are
free for your additions. The Pi's keyboard works too: `./whack /dev/fb0 /dev/input/event0`
and the keys Z X A S (holes), Q (start).

## How the buttons get here

```
button -> Arduino -> USB serial, 9600 baud -> ardino_kontroler.py
       -> virtual keyboard "Arduino2RetroPie Virtual Keyboard" -> whack
```

`pad.c` finds the virtual keyboard by its name and reads its key events: A=Z, B=X, C=A, D=S,
E=Q, F=W, joystick = arrows, joystick press = Enter. Each event carries the kernel's
timestamp (CLOCK_MONOTONIC). The Python script is started by the system; leave it as it is.

## The screen

The program draws into `/dev/fb0`. `fbcp` copies fb0 to the LCD, so the game is on the LCD
and on the HDMI monitor at the same time.

## Without the Raspberry Pi

`make preview && ./preview` draws three frames into image files. Useful for working on the
graphics on a PC.

## Files

| file | status |
|---|---|
| config.h | devices, sizes, timing |
| pad.c | ready: the buttons, polling and kernel-timestamped events |
| fb.c | ready: framebuffer and drawing |
| game.c | ready: the rules |
| draw.c | ready: game on the left, scoreboard on the right |
| main.c | **yours**: the naive loop, TODOs inside |
