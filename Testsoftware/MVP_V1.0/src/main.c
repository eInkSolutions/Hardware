/*
 * e-Paper-Bilderrahmen mit zwei Tastern:
 *   - beim Start alle *.bin im Root der SD-Karte suchen (alphabetisch sortiert)
 *   - erstes Bild anzeigen
 *   - Taster NEXT -> nächstes Bild, Taster PREV -> vorheriges Bild
 *     (am Ende/Anfang wird umgebrochen)
 */

#include <dirent.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "driver/gpio.h"
#include "driver/i2c_master.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "app_config.h" /* nur falls EPD_WIDTH/HEIGHT/BUF_BYTES hier liegen */
#include "bq25601.h"
#include "epd_driver.h"
#include "sd_card_c.h"

static const char *TAG = "main";

/* ---------- Konfiguration ---------- */

#define BTN_NEXT_PIN GPIO_NUM_1 /* TODO: Pin für "weiter" (GPIO0 = BOOT)  */
#define BTN_PREV_PIN GPIO_NUM_3 /* TODO: Pin für "zurück" anpassen         */

#define MAX_IMAGES 100  /* max. Anzahl Bilder auf der Karte          */
#define MAX_NAME_LEN 64 /* max. Länge eines Dateinamens inkl. '\0'   */
#define POLL_MS 20      /* Abfrageintervall Taster (wirkt als Entprellung) */

/* ---------- Bildliste ---------- */

static char s_images[MAX_IMAGES][MAX_NAME_LEN];
static int s_image_count = 0;

static bool has_bin_ext(const char *name) {
  size_t len = strlen(name);
  return len > 4 && strcasecmp(name + len - 4, ".bin") == 0;
}

static int cmp_names(const void *a, const void *b) {
  return strcasecmp((const char *)a, (const char *)b);
}

/* Sucht alle *.bin-Dateien im Verzeichnis und sortiert sie alphabetisch. */
static int scan_images(const char *dir_path) {
  s_image_count = 0;

  DIR *dir = opendir(dir_path);
  if (dir == NULL) {
    ESP_LOGE(TAG, "Kann Verzeichnis %s nicht öffnen", dir_path);
    return 0;
  }

  struct dirent *e;
  while ((e = readdir(dir)) != NULL) {
    if (e->d_type == DT_DIR)
      continue;
    if (e->d_name[0] == '.')
      continue; /* versteckte Dateien, z. B. macOS "._x.bin" */
    if (!has_bin_ext(e->d_name))
      continue;

    if (strlen(e->d_name) >= MAX_NAME_LEN) {
      ESP_LOGW(TAG, "Name zu lang, übersprungen: %s", e->d_name);
      continue;
    }
    if (s_image_count >= MAX_IMAGES) {
      ESP_LOGW(TAG, "Mehr als %d Bilder, Rest ignoriert", MAX_IMAGES);
      break;
    }
    strcpy(s_images[s_image_count++], e->d_name);
  }
  closedir(dir);

  qsort(s_images, s_image_count, MAX_NAME_LEN, cmp_names);

  ESP_LOGI(TAG, "%d Bild(er) gefunden:", s_image_count);
  for (int i = 0; i < s_image_count; i++) {
    ESP_LOGI(TAG, "  [%d] %s", i, s_images[i]);
  }
  return s_image_count;
}

/* ---------- Framebuffer ---------- */

/* Fallback-Testbild: horizontale Streifen.
 * Achtung: Farbcodes ggf. an die Spectra-6-Werte aus epd_driver.h
 * anpassen (üblich: 0 Schwarz, 1 Weiß, 2 Gelb, 3 Rot, 5 Blau, 6 Grün). */
static void generate_test_frame(uint8_t *frame) {
  const uint8_t num_colors = 6;
  const int stripe_height = EPD_HEIGHT / num_colors;

  for (int y = 0; y < EPD_HEIGHT; y++) {
    uint8_t color_index = y / stripe_height;
    if (color_index >= num_colors) {
      color_index = num_colors - 1;
    }
    uint8_t packed_pixel = (color_index << 4) | color_index;
    for (int x = 0; x < EPD_WIDTH / 2; x++) {
      frame[y * (EPD_WIDTH / 2) + x] = packed_pixel;
    }
  }
}

/* Liest genau EPD_BUF_BYTES aus der Datei in den Framebuffer. */
static esp_err_t load_frame_from_sd(const char *path, uint8_t *frame) {
  FILE *f = fopen(path, "rb");
  if (!f) {
    ESP_LOGE(TAG, "Kann %s nicht öffnen", path);
    return ESP_ERR_NOT_FOUND;
  }
  size_t n = fread(frame, 1, EPD_BUF_BYTES, f);
  int extra = fgetc(f); /* Datei darf nicht größer sein */
  fclose(f);

  if (n != EPD_BUF_BYTES || extra != EOF) {
    ESP_LOGE(TAG, "Falsche Dateigröße: %u gelesen (erwartet %d)%s", (unsigned)n,
             EPD_BUF_BYTES, extra != EOF ? ", Datei zu groß" : "");
    return ESP_ERR_INVALID_SIZE;
  }
  return ESP_OK;
}

/* Lädt Bild Nr. idx und malt es. Blockiert für die Dauer des Refreshs. */
static void show_image(int idx, uint8_t *frame) {
  char path[MAX_NAME_LEN + 32];
  snprintf(path, sizeof path, "%s/%s", sd_mount_point(), s_images[idx]);
  ESP_LOGI(TAG, "Zeige Bild %d/%d: %s", idx + 1, s_image_count, s_images[idx]);

  if (load_frame_from_sd(path, frame) != ESP_OK) {
    ESP_LOGW(TAG, "Fallback auf Testbild");
    generate_test_frame(frame);
  }

  /* Falls ab dem zweiten Bild nichts mehr passiert: Der Panel-Controller
   * muss nach epd_sleep() evtl. erst per Reset/Init wieder aufgeweckt
   * werden -- dann hier die passende Init-Funktion aus epd_driver.h
   * aufrufen, bevor epd_display() kommt. */
  epd_display(frame);
  epd_sleep();
  ESP_LOGI(TAG, "Refresh fertig");
}

/* ---------- Taster ---------- */

typedef struct {
  gpio_num_t pin;
  bool was_pressed;
} button_t;

static void buttons_init(void) {
  gpio_config_t cfg = {
      .pin_bit_mask = (1ULL << BTN_NEXT_PIN) | (1ULL << BTN_PREV_PIN),
      .mode = GPIO_MODE_INPUT,
      .pull_up_en = GPIO_PULLUP_ENABLE, /* Taster schaltet nach GND */
      .pull_down_en = GPIO_PULLDOWN_DISABLE,
      .intr_type = GPIO_INTR_DISABLE,
  };
  gpio_config(&cfg);
}

/* true genau einmal pro Druck (Flanke losgelassen -> gedrückt). */
static bool button_pressed_edge(button_t *b) {
  bool pressed = (gpio_get_level(b->pin) == 0);
  bool edge = pressed && !b->was_pressed;
  b->was_pressed = pressed;
  return edge;
}

/* ---------- main ---------- */

void app_main(void) {
  ESP_LOGI(TAG, "e-Paper Bilderrahmen startet");

  /* 1. I2C-Bus + Lade-IC */
  i2c_master_bus_handle_t bus_handle;
  i2c_master_bus_config_t i2c_mst_config = {
      .clk_source = I2C_CLK_SRC_DEFAULT,
      .i2c_port = I2C_NUM_0,
      .scl_io_num = GPIO_NUM_8,
      .sda_io_num = GPIO_NUM_7,
      .glitch_ignore_cnt = 7,
  };
  ESP_ERROR_CHECK(i2c_new_master_bus(&i2c_mst_config, &bus_handle));
  bq25601_init(bus_handle);

  /* 2. Framebuffer: 800 x 480 x 4 bpp = 192000 Bytes */
  uint8_t *frame = malloc(EPD_BUF_BYTES);
  if (frame == NULL) {
    ESP_LOGE(TAG, "Framebuffer-Allokation fehlgeschlagen");
    return;
  }

  /* 3. Display + Taster */
  ESP_ERROR_CHECK(epd_port_init());
  buttons_init();

  /* 4. SD-Karte mounten (bleibt gemountet) und Bilder suchen */
  if (sd_mount() != ESP_OK || scan_images(sd_mount_point()) == 0) {
    ESP_LOGE(TAG, "Keine Bilder verfügbar, zeige Testbild");
    generate_test_frame(frame);
    epd_display(frame);
    epd_sleep();
    while (1)
      vTaskDelay(pdMS_TO_TICKS(1000));
  }

  /* 5. Erstes Bild anzeigen, dann auf Taster warten */
  int idx = 0;
  show_image(idx, frame);

  button_t btn_next = {.pin = BTN_NEXT_PIN, .was_pressed = true};
  button_t btn_prev = {.pin = BTN_PREV_PIN, .was_pressed = true};

  while (1) {
    if (button_pressed_edge(&btn_next)) {
      idx = (idx + 1) % s_image_count;
      show_image(idx, frame);
    } else if (button_pressed_edge(&btn_prev)) {
      idx = (idx - 1 + s_image_count) % s_image_count;
      show_image(idx, frame);
    }
    vTaskDelay(pdMS_TO_TICKS(POLL_MS));
  }
}
