#pragma once

#include <stddef.h>
#include <stdint.h>
#include "esp_err.h"
#include "driver/i2c_master.h"

/*
 * The I2C bus shared by the MPU6050 and the OLED.
 *
 * TODO: two tasks use this bus. Protect it. Remember that whoever holds the bus decides how
 * long everybody else waits for it.
 */

void i2c_bus_init(void);

/* Adds a device on the bus (7-bit address). */
i2c_master_dev_handle_t i2c_bus_add(uint8_t addr);

/* Returns ESP_OK if something answers at this address. */
esp_err_t i2c_bus_probe(uint8_t addr);

esp_err_t i2c_bus_write(i2c_master_dev_handle_t dev, const uint8_t *data, size_t len);
esp_err_t i2c_bus_write_read(i2c_master_dev_handle_t dev, const uint8_t *out, size_t out_len,
                             uint8_t *in, size_t in_len);
