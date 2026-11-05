#include "lis3dh.h"
#include "esp_log.h"

static const char *TAG = "LIS3DH";
static i2c_master_dev_handle_t lis3dh_dev;

// Initialisation
esp_err_t lis3dh_init(i2c_master_bus_handle_t bus_handle) {
  esp_err_t ret;
  // adding I2C Device
  i2c_device_config_t dev_cfg = {
      .dev_addr_length = I2C_ADDR_BIT_LEN_7,
      .device_address = 0x19,
      .scl_speed_hz = 100000,
  };

  ret = i2c_master_bus_add_device(bus_handle, &dev_cfg, &lis3dh_dev);
  if (ret != ESP_OK) {
    ESP_LOGE(TAG, "Failed to add LIS3DH to I2C bus");
    return ret;
  }
  // WHO_AM_I Register lesen
  uint8_t reg = LIS3DH_WHO_AM_I;
  uint8_t who_am_i = 0;

  ret = i2c_master_transmit_receive(lis3dh_dev, &reg, 1, &who_am_i, 1, -1);

  if (ret != ESP_OK) {
    ESP_LOGE(TAG, "I2C communication failed");
    return ret;
  }
  if (who_am_i != 0x33) {
    ESP_LOGE(TAG, "Unexpected WHO_AM_I: 0x%02X", who_am_i);
    return ESP_ERR_NOT_FOUND;
  }
  ESP_LOGI(TAG, "LIS3DH detected!");
  // CRTL_REG1
  // 100Hz, Normal Mode, X/Y/Z enabled
  uint8_t ctrl_reg1[] = {LIS3DH_CTRL_REG1, 0x57};

  ret = i2c_master_transmit(lis3dh_dev, ctrl_reg1, sizeof(ctrl_reg1), -1);
  if (ret != ESP_OK)
    return ret;

  // CRTL_REG4
  // BDU = 1
  // Full Scale = +/- 2g
  // High Resolution = 1
  uint8_t crtl_reg4[] = {LIS3DH_CTRL_REG4, 0x88};
  ret = i2c_master_transmit(lis3dh_dev, crtl_reg4, sizeof(crtl_reg4), -1);
  ESP_LOGI(TAG, "LIS3DH initilaised successfull");
  return ESP_OK;
}
esp_err_t lis3dh_read_accel(int16_t *x, int16_t *y, int16_t *z) {
  uint8_t reg = LIS3DH_OUT_X_L | 0x80;
  uint8_t data[6];

  esp_err_t ret = i2c_master_transmit_receive(lis3dh_dev, &reg, 1, data, 6, -1);

  if (ret != ESP_OK) {
    return ret;
  }
  // 16-Bit Werte zusammensetzen (Little Endian)
  int16_t raw_x = (int16_t)((data[1] << 8) | data[0]);
  int16_t raw_y = (int16_t)((data[3] << 8) | data[2]);
  int16_t raw_z = (int16_t)((data[5] << 8) | data[4]);

  // High-Resolution: 12-Bit linksbündig -> 12-Bit Messwert
  *x = raw_x / 16;
  *y = raw_y / 16;
  *z = raw_z / 16;

  return ESP_OK;
}
