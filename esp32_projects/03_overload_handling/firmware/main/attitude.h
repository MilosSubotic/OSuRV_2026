#pragma once

#include "mpu6050.h"

/*
 * Tilt estimate from the gyro and the accelerometer (complementary filter).
 * Ready to use, nothing to do here.
 */

typedef struct {
    float pitch;   /* degrees, nose up positive */
    float roll;    /* degrees, right wing down positive */
} attitude_t;

/* Measures the gyro offset. Keep the board still during the call (about 1 s). */
void attitude_calibrate(void);

/* One filter step. dt in seconds. */
void attitude_update(attitude_t *a, const imu_sample_t *s, float dt);
