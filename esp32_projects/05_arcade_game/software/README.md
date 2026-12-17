# Whack-a-Mole: starting code

Builds and runs as is on the Raspberry Pi 2.

## 1. The Arduino (once)

The Arduino with the joystick shield needs its own small program:
`../arduino/whack_pad/whack_pad.ino`.

1. Connect the Arduino to a computer with the Arduino IDE.
2. Open `whack_pad.ino`, choose the board **Arduino Uno** and its port, click **Upload**.
3. Plug the Arduino back into the Raspberry Pi.

This replaces whatever was on the Arduino before. The shield's power switch stays on 5 V
(the Arduino Uno works at 5 V).

Check it on the Pi: `cat /dev/ttyACM0` (or `/dev/ttyUSB0`) prints a line for every button.
Stop with `Ctrl+C`.

## 2. Build and run

```
make
./whack
```

Stop it with `Ctrl+C`. If RetroPie's menu is running, quit it first (F4 on the keyboard).

Buttons: **A-D** hit the holes, **E** starts a new game. **F**, **K** (press the joystick)
and the joystick are free for your additions.

## The screen

The program draws into a Linux framebuffer, `/dev/fb0` by default. On this Raspberry Pi
`fbcp` copies fb0 (the HDMI picture) to the LCD, so the game appears on both. Check:

```
ls /dev/fb*
cat /sys/class/graphics/fb*/name
pgrep -a fbcp
```

Other devices are given on the command line: `./whack /dev/fb1 /dev/ttyUSB0`
(framebuffer, then the Arduino's serial port). If you draw straight into the LCD's
framebuffer, stop `fbcp` first, or it will draw over the game.

## Without the Raspberry Pi

`make preview && ./preview` draws three frames into image files, without the LCD or the
Arduino. Useful for working on the graphics on a PC.

## Files

| file | status |
|---|---|
| config.h | devices, sizes, timing |
| pad.c | ready: the Arduino over USB, polling and timestamped events |
| fb.c | ready: framebuffer and drawing |
| game.c | ready: the rules |
| draw.c | ready: game on the left, scoreboard on the right |
| main.c | **yours**: the naive loop, TODOs inside |
| ../arduino/whack_pad | ready: the Arduino program |
