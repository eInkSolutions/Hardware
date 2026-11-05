#pragma once

#include "driver/i2c_master.h"
#include "esp_err.h"
#include <stdint.h>

#define LIS3DH_I2C_ADDR 0x18

// Register
#define LIS3DH_WHO_AM_I 0x0F
#define LIS3DH_CTRL_REG1 0x20
#define LIS3DH_CTRL_REG4 0x23
#define LIS3DH_OUT_X_L 0x28

esp_err_t lis3dh_init(i2c_master_bus_handle_t bus_handle);
esp_err_t lis3dh_read_accel(int16_t *x, int16_t *y, int16_t *z);
