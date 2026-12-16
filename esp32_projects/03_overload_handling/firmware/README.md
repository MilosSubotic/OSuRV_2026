# Apollo 11: starting code

Builds and runs as is. Tested with ESP-IDF v6.1.

```
idf.py set-target esp32
idf.py -p /dev/ttyUSB0 flash monitor
```

Keep the board still for about a second after reset, the gyro is being calibrated.

## What you get

| | |
|---|---|
| OLED | artificial horizon, pitch and roll, missed IMU deadlines, radar state |
| Serial port | telemetry once a second |
| Button M | radar on / off |
| Red LED + buzzer | alarm 1202 (not driven yet, that is your job) |
| Green / yellow / blue LED | trace pins: high while imu_task, a radar job, the display transfer runs |

Put the logic analyzer or the oscilloscope on the three trace LEDs.

## What you will see

1. Radar off: `imu late max` is already several milliseconds and `missed` is growing.
   Find out why. Hint: look at what the display does on the I2C bus.
2. Press M, radar on: everything gets much worse. Find out why.

## Files

| file | status |
|---|---|
| config.h | pins, timing, priorities |
| mpu6050.c, attitude.c | ready |
| oled.c, display.c | ready |
| outputs.c | ready |
| i2c_bus.c | TODO |
| radar.c | TODO |
| stats.c | TODO |
| tasks.c | TODO |

Every TODO is marked in the code.

## OLED

If the picture is shifted by 2 pixels (1.3" SH1106), set `OLED_COL_OFFSET 2`.
If it is upside down, set `OLED_FLIP 1`. Both are in config.h.
