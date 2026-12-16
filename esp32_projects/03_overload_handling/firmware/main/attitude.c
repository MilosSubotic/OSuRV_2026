#include "attitude.h"

#include <math.h>
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define RAD2DEG 57.29578f
#define ALPHA   0.98f      /* trust the gyro for fast changes, the accelerometer for the long run */

static float s_off_x, s_off_y;
static int s_first = 1;

void attitude_calibrate(void)
{
    imu_sample_t s;
    float sx = 0, sy = 0;
    int n = 0;
    for (int i = 0; i < 100; i++) {
        if (mpu6050_read(&s)) { sx += s.gx; sy += s.gy; n++; }
        vTaskDelay(pdMS_TO_TICKS(10));
    }
    if (n) { s_off_x = sx / n; s_off_y = sy / n; }
    printf("gyro offset: %.2f %.2f deg/s\n", s_off_x, s_off_y);
}

void attitude_update(attitude_t *a, const imu_sample_t *s, float dt)
{
    const float roll_acc  = atan2f(s->ay, s->az) * RAD2DEG;
    const float pitch_acc = atan2f(-s->ax, sqrtf(s->ay * s->ay + s->az * s->az)) * RAD2DEG;
    if (s_first) { a->roll = roll_acc; a->pitch = pitch_acc; s_first = 0; return; }
    a->roll  = ALPHA * (a->roll  + (s->gx - s_off_x) * dt) + (1 - ALPHA) * roll_acc;
    a->pitch = ALPHA * (a->pitch + (s->gy - s_off_y) * dt) + (1 - ALPHA) * pitch_acc;
}
