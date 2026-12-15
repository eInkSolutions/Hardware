#include "sd_card_c.h"
#include "sd_card_cxx.hpp"

/* Eine einzige SdCard-Instanz, beim ersten Aufruf erzeugt. */
static sdcard::SdCard &card() {
  static sdcard::SdCard instance(sdcard::Config{
      .interface = sdcard::Interface::SDMMC,
      .mount_point = "/sdcard",
      .format_if_mount_failed = false,
      .max_files = 5,
      .allocation_unit_size = 16 * 1024,
  });
  return instance;
}

extern "C" esp_err_t sd_mount(void) {
  return card().begin() ? ESP_OK : ESP_FAIL;
}

extern "C" void sd_unmount(void) { card().end(); }

extern "C" const char *sd_mount_point(void) { return card().mountPoint(); }
