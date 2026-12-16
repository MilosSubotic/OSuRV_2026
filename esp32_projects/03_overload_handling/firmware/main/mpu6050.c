#include "mpu6050.h"

#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "i2c_bus.h"

#define MPU_ADDR 0x68

static i2c_master_dev_handle_t s_dev;

static void reg_write(uint8_t reg, uint8_t val)
{
    const uint8_t buf[2] = { reg, val };
    i2c_bus_write(s_dev, buf, sizeof buf);
}

bool mpu6050_init(void)
{
    if (i2c_bus_probe(MPU_ADDR) != ESP_OK) {
        printf("MPU6050 not found at 0x%02X\n", MPU_ADDR);
        return false;
    }
    s_dev = i2c_bus_add(MPU_ADDR);
    reg_write(0x6B, 0x00);      /* wake up */
    vTaskDelay(pdMS_TO_TICKS(50));
    reg_write(0x1A, 0x03);      /* digital low-pass filter ~44 Hz */
    reg_write(0x1B, 0x00);      /* gyro +-250 deg/s -> 131 LSB per deg/s */
    reg_write(0x1C, 0x00);      /* accel +-2 g -> 16384 LSB per g */
    return true;
}

bool mpu6050_read(imu_sample_t *s)
{
    const uint8_t reg = 0x3B;
    uint8_t b[14];
    if (i2c_bus_write_read(s_dev, &reg, 1, b, sizeof b) != ESP_OK) return false;
    int16_t v[7];
    for (int i = 0; i < 7; i++) v[i] = (int16_t)(b[2 * i] << 8 | b[2 * i + 1]);
    s->ax = v[0] / 16384.0f;  s->ay = v[1] / 16384.0f;  s->az = v[2] / 16384.0f;
    s->gx = v[4] / 131.0f;    s->gy = v[5] / 131.0f;    s->gz = v[6] / 131.0f;
    return true;
}
