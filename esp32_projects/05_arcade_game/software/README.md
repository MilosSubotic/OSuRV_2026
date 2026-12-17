# Whack-a-Mole: starting code

Builds and runs as is on the Raspberry Pi 2.

```
make
./whack
```

Stop it with `Ctrl+C`.

Buttons: **A-D** hit the holes, **E** starts a new game, **F** is free for your additions.

## One-time setup of the LCD

The LCD needs the Waveshare driver (device tree overlay `waveshare35a`), see the
[Waveshare wiki](https://www.waveshare.com/wiki/3.5inch_RPi_LCD_(A)).
After a reboot the LCD is a framebuffer device. Check which one:

```
ls /dev/fb*
cat /sys/class/graphics/fb*/name
```

The program uses `/dev/fb1` by default. If the LCD is another one, run `./whack /dev/fb0`.
Do not run `fbcp` at the same time, it would draw over the game.

## Wiring

See `../hardware/wiring.svg`. The shield's power switch must be on **3.3 V**, never on 5 V.

## Without the Raspberry Pi

`make preview && ./preview` draws three frames into image files, without the LCD or the
buttons. Useful for working on the graphics on a PC.

## Files

| file | status |
|---|---|
| config.h | pins, sizes, timing |
| buttons.c | ready: polling, and kernel-timestamped edge events |
| fb.c | ready: framebuffer and drawing |
| game.c | ready: the rules |
| draw.c | ready: game on the left, scoreboard on the right |
| main.c | **yours**: the naive loop, TODOs inside |
