#include "bq25601.h"
#include "esp_log.h"

static const char *TAG = "BQ25601";
static i2c_master_dev_handle_t bq25601_dev;

// Initialisation
esp_err_t bq25601_init(i2c_master_bus_handle_t bus_handle) {
  esp_err_t ret;
  // adding I2C Device
  i2c_device_config_t dev_cfg = {
      .dev_addr_length = I2C_ADDR_BIT_LEN_7,
      .device_address = BQ25601_I2C_ADDR,
      .scl_speed_hz = 100000,
  };

  ret = i2c_master_bus_add_device(bus_handle, &dev_cfg, &bq25601_dev);
  if (ret != ESP_OK) {
    ESP_LOGE(TAG, "Failed to add BQ25601 to I2C bus");
    return ret;
  }
  // Register 0x0B lesen
  uint8_t reg = BQ25601_REG0B;
  uint8_t reg0b = 0;

  ret = i2c_master_transmit_receive(bq25601_dev, &reg, 1, &reg0b, 1, -1);

  if (ret != ESP_OK) {
    ESP_LOGE(TAG, "I2C communication failed");
    return ret;
  }
  uint8_t part_number = (reg0b >> 3) & 0x0F;
  if (part_number != 0x02) {
    ESP_LOGE(TAG, "Unexpected Part Number: 0x%02X", part_number);
    return ESP_ERR_NOT_FOUND;
  }
  ESP_LOGI(TAG, "BQ25601 detected!");

  // Register 0x00 schreiben
  uint8_t crtl_reg00[] = {BQ25601_REG00, BQ25601_REG00_init};
  ret = i2c_master_transmit(bq25601_dev, crtl_reg00, sizeof(crtl_reg00), -1);
  // Register 0x00 lesen
  reg = BQ25601_REG00;
  uint8_t reg00 = 0;
  ret = i2c_master_transmit_receive(bq25601_dev, &reg, 1, &reg00, 1, -1);
  ESP_LOGE(TAG, "Reg00 is: 0x%02X", reg00);

  // Register 0x01 schreiben
  uint8_t crtl_reg01[] = {BQ25601_REG01, BQ25601_REG01_init};
  ret = i2c_master_transmit(bq25601_dev, crtl_reg01, sizeof(crtl_reg01), -1);
  // Register 0x01 lesen
  reg = BQ25601_REG01;
  uint8_t reg01 = 0;
  ret = i2c_master_transmit_receive(bq25601_dev, &reg, 1, &reg01, 1, -1);
  ESP_LOGE(TAG, "Reg01 is: 0x%02X", reg01);

  // Register 0x02 schreiben
  uint8_t crtl_reg02[] = {BQ25601_REG02, BQ25601_REG02_init};
  ret = i2c_master_transmit(bq25601_dev, crtl_reg02, sizeof(crtl_reg02), -1);
  // Register 0x02 lesen
  reg = BQ25601_REG02;
  uint8_t reg02 = 0;
  ret = i2c_master_transmit_receive(bq25601_dev, &reg, 1, &reg02, 1, -1);
  ESP_LOGE(TAG, "Reg02 is: 0x%02X", reg02);

  // Register 0x03 schreiben
  uint8_t crtl_reg03[] = {BQ25601_REG03, BQ25601_REG03_init};
  ret = i2c_master_transmit(bq25601_dev, crtl_reg03, sizeof(crtl_reg03), -1);
  // Register 0x03 lesen
  reg = BQ25601_REG03;
  uint8_t reg03 = 0;
  ret = i2c_master_transmit_receive(bq25601_dev, &reg, 1, &reg03, 1, -1);
  ESP_LOGE(TAG, "Reg03 is: 0x%02X", reg03);

  // Register 0x04 schreiben
  uint8_t crtl_reg04[] = {BQ25601_REG04, BQ25601_REG04_init};
  ret = i2c_master_transmit(bq25601_dev, crtl_reg04, sizeof(crtl_reg04), -1);
  // Register 0x04 lesen
  reg = BQ25601_REG04;
  uint8_t reg04 = 0;
  ret = i2c_master_transmit_receive(bq25601_dev, &reg, 1, &reg04, 1, -1);
  ESP_LOGE(TAG, "Reg04 is: 0x%02X", reg04);

  // Register 0x05 schreiben
  uint8_t crtl_reg05[] = {BQ25601_REG05, BQ25601_REG05_init};
  ret = i2c_master_transmit(bq25601_dev, crtl_reg05, sizeof(crtl_reg05), -1);
  // Register 0x03 lesen
  reg = BQ25601_REG05;
  uint8_t reg05 = 0;
  ret = i2c_master_transmit_receive(bq25601_dev, &reg, 1, &reg05, 1, -1);
  ESP_LOGE(TAG, "Reg05 is: 0x%02X", reg05);

  // Register 0x06 schreiben
  uint8_t crtl_reg06[] = {BQ25601_REG06, BQ25601_REG06_init};
  ret = i2c_master_transmit(bq25601_dev, crtl_reg06, sizeof(crtl_reg06), -1);
  // Register 0x06 lesen
  reg = BQ25601_REG06;
  uint8_t reg06 = 0;
  ret = i2c_master_transmit_receive(bq25601_dev, &reg, 1, &reg06, 1, -1);
  ESP_LOGE(TAG, "Reg06 is: 0x%02X", reg06);

  // Register 0x07 schreiben
  uint8_t crtl_reg07[] = {BQ25601_REG07, BQ25601_REG07_init};
  ret = i2c_master_transmit(bq25601_dev, crtl_reg07, sizeof(crtl_reg07), -1);
  // Register 0x07 lesen
  reg = BQ25601_REG07;
  uint8_t reg07 = 0;
  ret = i2c_master_transmit_receive(bq25601_dev, &reg, 1, &reg07, 1, -1);
  ESP_LOGE(TAG, "Reg07 is: 0x%02X", reg07);

  // Register 0x08 lesen
  reg = BQ25601_REG08;
  uint8_t reg08 = 0;
  ret = i2c_master_transmit_receive(bq25601_dev, &reg, 1, &reg08, 1, -1);
  ESP_LOGE(TAG, "Reg08 is: 0x%02X", reg08);

  // Register 0x09 lesen
  reg = BQ25601_REG09;
  uint8_t reg09 = 0;
  ret = i2c_master_transmit_receive(bq25601_dev, &reg, 1, &reg09, 1, -1);
  ESP_LOGE(TAG, "Reg09 is: 0x%02X", reg09);

  // Register 0x0A lesen
  reg = BQ25601_REG0A;
  uint8_t reg0A = 0;
  ret = i2c_master_transmit_receive(bq25601_dev, &reg, 1, &reg0A, 1, -1);
  ESP_LOGE(TAG, "Reg0A is: 0x%02X", reg0A);

  // Register 0x0B lesen
  reg = BQ25601_REG0B;
  uint8_t reg0B = 0;
  ret = i2c_master_transmit_receive(bq25601_dev, &reg, 1, &reg0B, 1, -1);
  ESP_LOGE(TAG, "Reg0B is: 0x%02X", reg0B);

  if (!(reg00 == BQ25601_REG00_init) || !(reg01 == BQ25601_REG01_init) ||
      !(reg02 == BQ25601_REG02_init) || !(reg03 == BQ25601_REG03_init) ||
      !(reg04 == BQ25601_REG04_init) || !(reg05 == BQ25601_REG05_init) ||
      !(reg06 == BQ25601_REG06_init) || !(reg07 == BQ25601_REG07_init)) {
    ESP_LOGE(TAG, "BQ25601 is wrongly configured");
    return ESP_ERR_NOT_FOUND;
  }
  return ESP_OK;
}

esp_err_t enable_charging() {
  // GPIO als Output konfigurieren
  gpio_config_t io_conf = {.pin_bit_mask = (1ULL << CHARGE_ENABLE_GPIO),
                           .mode = GPIO_MODE_OUTPUT,
                           .pull_up_en = GPIO_PULLUP_DISABLE,
                           .pull_down_en = GPIO_PULLDOWN_DISABLE,
                           .intr_type = GPIO_INTR_DISABLE};

  ESP_ERROR_CHECK(gpio_config(&io_conf));

  // LOW setzen (0 V)
  gpio_set_level(CHARGE_ENABLE_GPIO, 0);

  return ESP_OK;
}
