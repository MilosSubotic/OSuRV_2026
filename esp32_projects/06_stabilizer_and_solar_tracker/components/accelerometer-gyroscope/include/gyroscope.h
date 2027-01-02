#ifndef GYROSCOPE_H
#define GYROSCOPE_H

#include "driver/i2c_master.h"
#include "esp_err.h"

extern i2c_master_bus_handle_t bus_handle;

void i2c_init(void);

extern i2c_master_dev_handle_t mpu_handle;

void mpu6050_init(void);

#endif //GYROSCOPE_H