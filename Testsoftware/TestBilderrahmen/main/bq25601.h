#pragma once

#include "driver/gpio.h"
#include "driver/i2c_master.h"
#include "esp_err.h"
#include <stdint.h>

#define BQ25601_I2C_ADDR 0x6B
#define CHARGE_ENABLE_GPIO 6

// Register
#define BQ25601_REG00 0x00
#define BQ25601_REG01 0x01
#define BQ25601_REG02 0x02
#define BQ25601_REG03 0x03
#define BQ25601_REG04 0x04
#define BQ25601_REG05 0x05
#define BQ25601_REG06 0x06
#define BQ25601_REG07 0x07
#define BQ25601_REG08 0x08
#define BQ25601_REG09 0x09
#define BQ25601_REG0A 0x0A
#define BQ25601_REG0B 0x0B

#define BQ25601_REG00_init 0x1D
#define BQ25601_REG01_init 0x1C
#define BQ25601_REG02_init 0x08
#define BQ25601_REG03_init 0x10
#define BQ25601_REG04_init 0x58
#define BQ25601_REG05_init 0x8D
#define BQ25601_REG06_init 0x66
#define BQ25601_REG07_init 0x4C

esp_err_t bq25601_init(i2c_master_bus_handle_t bus_handle);
esp_err_t enable_charging();
// esp_err_t bq25601h_read_event();
