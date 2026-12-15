#pragma once

/* C-Schnittstelle für die C++-Komponente sd_card_cxx.
 * Kann aus .c- und .cpp-Dateien eingebunden werden. */

#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Mountet die SD-Karte (SDMMC) unter /sdcard. ESP_OK bei Erfolg. */
esp_err_t sd_mount(void);

/* Unmountet die SD-Karte. */
void sd_unmount(void);

/* Liefert den Mount-Point, z. B. "/sdcard". */
const char *sd_mount_point(void);

#ifdef __cplusplus
}
#endif
