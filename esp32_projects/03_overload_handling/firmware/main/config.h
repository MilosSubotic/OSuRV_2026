#pragma once

/*
 * All pins, priorities and timing parameters in one place.
 * Board 2 (ESP32 DevKit), see hardware/wiring.svg.
 */

/* ---------- Pins ---------- */
#define PIN_SDA            21   /* MPU6050 and OLED share this I2C bus */
#define PIN_SCL            22
#define PIN_RADAR_SWITCH   18   /* button M: radar on / off (pressed = 0, internal pull-up) */

#define PIN_LED_ALARM      13   /* red:    alarm 1202 */
#define PIN_TRACE_IMU      27   /* green:  high while imu_task works      } for the logic analyzer */
#define PIN_TRACE_RADAR    25   /* yellow: high while a radar job runs    } or oscilloscope       */
#define PIN_TRACE_DISPLAY  32   /* blue:   high while the display is sent } over I2C              */
#define PIN_BUZZER         23

/* ---------- Attitude loop ---------- */
#define IMU_PERIOD_MS      10   /* 100 Hz */
#define IMU_LATE_LIMIT_US  5000 /* a sample taken more than 5 ms late counts as a missed deadline */

/* ---------- Display ---------- */
#define DISPLAY_PERIOD_MS  50   /* about 20 frames per second */
#define OLED_COL_OFFSET    0    /* 0 = SSD1306 (0.96"), 2 = SH1106 (1.3") */
#define OLED_FLIP          0    /* 1 = rotate the picture by 180 degrees */

/* ---------- Radar ---------- */
#define RADAR_MIN_US       1000 /* a spurious interrupt every 1-4 ms while the radar is on */
#define RADAR_MAX_US       4000
#define RADAR_JOB_US       2000 /* each radar job keeps the CPU busy for 2 ms */
#define RADAR_SLOTS        7    /* the Apollo guidance computer had seven core sets */

#define TELEMETRY_PERIOD_MS 1000

/* ---------- Cores and priorities ---------- */
#define CORE_APP           1    /* everything runs on core 1, the radar interrupt too */

#define PRIO_IMU           7    /* highest */
#define PRIO_EXECUTIVE     6
#define PRIO_DISPLAY       4
#define PRIO_BUTTON        3
#define PRIO_RADAR         2
#define PRIO_TELEMETRY     1    /* lowest */

#define STACK_SIZE         4096
