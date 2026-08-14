/* ESP-IDF esp32-camera glue for Klin — JPEG DVP device capture. */
#include "cam_idf.h"

#include <string.h>

#include "esp_camera.h"
#include "esp_err.h"
#include "esp_log.h"

static const char *TAG = "klin_cam";

static camera_config_t s_cfg;
static int s_pins_set;
static int s_inited;
static int s_width;
static int s_height;
static int s_last_len;

static void klin_cam_defaults(void) {
  memset(&s_cfg, 0, sizeof(s_cfg));
  s_cfg.pin_pwdn = -1;
  s_cfg.pin_reset = -1;
  s_cfg.pin_xclk = -1;
  s_cfg.pin_sccb_sda = -1;
  s_cfg.pin_sccb_scl = -1;
  s_cfg.pin_d7 = -1;
  s_cfg.pin_d6 = -1;
  s_cfg.pin_d5 = -1;
  s_cfg.pin_d4 = -1;
  s_cfg.pin_d3 = -1;
  s_cfg.pin_d2 = -1;
  s_cfg.pin_d1 = -1;
  s_cfg.pin_d0 = -1;
  s_cfg.pin_vsync = -1;
  s_cfg.pin_href = -1;
  s_cfg.pin_pclk = -1;
  s_cfg.xclk_freq_hz = 20000000;
  s_cfg.ledc_timer = LEDC_TIMER_0;
  s_cfg.ledc_channel = LEDC_CHANNEL_0;
  s_cfg.pixel_format = PIXFORMAT_JPEG;
  s_cfg.frame_size = FRAMESIZE_QVGA;
  s_cfg.jpeg_quality = 12;
  s_cfg.fb_count = 1;
  s_cfg.fb_location = CAMERA_FB_IN_PSRAM;
  s_cfg.grab_mode = CAMERA_GRAB_WHEN_EMPTY;
  s_pins_set = 0;
  s_inited = 0;
  s_width = 0;
  s_height = 0;
  s_last_len = 0;
}

static int klin_cam_ensure_defaults(void) {
  static int once;
  if (!once) {
    klin_cam_defaults();
    once = 1;
  }
  return 0;
}

int klin_cam_set_pins(int pwdn, int reset, int xclk, int sda, int scl, int d7,
                      int d6, int d5, int d4, int d3, int d2, int d1, int d0,
                      int vsync, int href, int pclk) {
  klin_cam_ensure_defaults();
  if (s_inited) {
    return ESP_ERR_INVALID_STATE;
  }
  s_cfg.pin_pwdn = pwdn;
  s_cfg.pin_reset = reset;
  s_cfg.pin_xclk = xclk;
  s_cfg.pin_sccb_sda = sda;
  s_cfg.pin_sccb_scl = scl;
  s_cfg.pin_d7 = d7;
  s_cfg.pin_d6 = d6;
  s_cfg.pin_d5 = d5;
  s_cfg.pin_d4 = d4;
  s_cfg.pin_d3 = d3;
  s_cfg.pin_d2 = d2;
  s_cfg.pin_d1 = d1;
  s_cfg.pin_d0 = d0;
  s_cfg.pin_vsync = vsync;
  s_cfg.pin_href = href;
  s_cfg.pin_pclk = pclk;
  s_pins_set = 1;
  return ESP_OK;
}

int klin_cam_set_xclk_hz(int hz) {
  klin_cam_ensure_defaults();
  if (s_inited) {
    return ESP_ERR_INVALID_STATE;
  }
  if (hz <= 0) {
    return ESP_ERR_INVALID_ARG;
  }
  s_cfg.xclk_freq_hz = hz;
  return ESP_OK;
}

int klin_cam_set_framesize(int framesize) {
  klin_cam_ensure_defaults();
  if (s_inited) {
    return ESP_ERR_INVALID_STATE;
  }
  if (framesize < 0 || framesize >= (int)FRAMESIZE_INVALID) {
    return ESP_ERR_INVALID_ARG;
  }
  s_cfg.frame_size = (framesize_t)framesize;
  return ESP_OK;
}

int klin_cam_set_jpeg_quality(int quality) {
  klin_cam_ensure_defaults();
  if (s_inited) {
    return ESP_ERR_INVALID_STATE;
  }
  if (quality < 0 || quality > 63) {
    return ESP_ERR_INVALID_ARG;
  }
  s_cfg.jpeg_quality = quality;
  return ESP_OK;
}

int klin_cam_set_fb_count(int count) {
  klin_cam_ensure_defaults();
  if (s_inited) {
    return ESP_ERR_INVALID_STATE;
  }
  if (count < 1 || count > 2) {
    return ESP_ERR_INVALID_ARG;
  }
  s_cfg.fb_count = (size_t)count;
  return ESP_OK;
}

int klin_cam_set_fb_in_psram(int enable) {
  klin_cam_ensure_defaults();
  if (s_inited) {
    return ESP_ERR_INVALID_STATE;
  }
  s_cfg.fb_location = enable ? CAMERA_FB_IN_PSRAM : CAMERA_FB_IN_DRAM;
  return ESP_OK;
}

int klin_cam_init(void) {
  klin_cam_ensure_defaults();
  if (s_inited) {
    return ESP_ERR_INVALID_STATE;
  }
  if (!s_pins_set) {
    ESP_LOGE(TAG, "set_pins before init");
    return ESP_ERR_INVALID_STATE;
  }
  if (s_cfg.pin_xclk < 0 || s_cfg.pin_pclk < 0 || s_cfg.pin_vsync < 0) {
    return ESP_ERR_INVALID_ARG;
  }
  esp_err_t err = esp_camera_init(&s_cfg);
  if (err != ESP_OK) {
    ESP_LOGE(TAG, "esp_camera_init: %s", esp_err_to_name(err));
    return (int)err;
  }
  s_inited = 1;
  return ESP_OK;
}

int klin_cam_capture(uint8_t *out, int max_len) {
  if (!s_inited) {
    return ESP_ERR_INVALID_STATE;
  }
  if (out == NULL || max_len < 1) {
    return ESP_ERR_INVALID_ARG;
  }
  camera_fb_t *fb = esp_camera_fb_get();
  if (fb == NULL) {
    return ESP_FAIL;
  }
  s_width = (int)fb->width;
  s_height = (int)fb->height;
  s_last_len = (int)fb->len;
  if ((int)fb->len > max_len) {
    esp_camera_fb_return(fb);
    return ESP_ERR_NO_MEM;
  }
  memcpy(out, fb->buf, fb->len);
  int n = (int)fb->len;
  esp_camera_fb_return(fb);
  return n;
}

int klin_cam_width(void) { return s_width; }

int klin_cam_height(void) { return s_height; }

int klin_cam_last_len(void) { return s_last_len; }

int klin_cam_stop(void) {
  if (!s_inited) {
    return ESP_OK;
  }
  esp_err_t err = esp_camera_deinit();
  s_inited = 0;
  s_pins_set = 0;
  klin_cam_defaults();
  return (int)err;
}

int klin_cam_jpeg_soft_max(void) { return KLIN_CAM_JPEG_SOFT_MAX; }
