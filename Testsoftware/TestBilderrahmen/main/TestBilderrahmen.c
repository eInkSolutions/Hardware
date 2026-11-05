
#include "bq25601.h"
#include "driver/i2c_master.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "lis3dh.h"
static const char *TAG = "MAIN";

void app_main(void) {
  // Reset the pin and configure it as an output
  i2c_master_bus_handle_t bus_handle;
  i2c_master_bus_config_t i2c_mst_config = {
      .clk_source = I2C_CLK_SRC_DEFAULT,
      .i2c_port = I2C_NUM_0,
      .scl_io_num = GPIO_NUM_8,
      .sda_io_num = GPIO_NUM_7,
      .glitch_ignore_cnt = 7, // was das?
  };

  ESP_ERROR_CHECK(i2c_new_master_bus(&i2c_mst_config, &bus_handle));
  ESP_ERROR_CHECK(lis3dh_init(bus_handle));
  ESP_ERROR_CHECK(bq25601_init(bus_handle));
  ESP_ERROR_CHECK(enable_charging());
  int16_t x, y, z;

  while (1) {
    if (lis3dh_read_accel(&x, &y, &z) == ESP_OK) {
      ESP_LOGI(TAG, "X: %.3f g | Y: %.3f g | Z: %.3f g", x * 0.001f, y * 0.001f,
               z * 0.001f);
    } else {
      ESP_LOGE(TAG, "failed to read LIS3DH");
    };
    vTaskDelay(pdMS_TO_TICKS(100));
  }
}
