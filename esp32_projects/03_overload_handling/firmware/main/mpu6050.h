#pragma once

#include <stdbool.h>

/* MPU6050 gyroscope and accelerometer. Ready to use, nothing to do here. */

typedef struct {
    float ax, ay, az;   /* acceleration, g */
    float gx, gy, gz;   /* rotation rate, degrees per second */
} imu_sample_t;

/* Wakes the sensor up: +-2 g, +-250 deg/s, 44 Hz low-pass filter. */
bool mpu6050_init(void);

/* Reads one sample (14 bytes over I2C, about 0.4 ms). */
bool mpu6050_read(imu_sample_t *s);
