/* Host smoke stubs — no ESP-IDF. */
#include "cam_idf.h"

#include <string.h>

static int s_inited;
static int s_pins;
static uint8_t s_fake[] = {0xff, 0xd8, 0xff, 0xd9};

int klin_cam_set_pins(int pwdn, int reset, int xclk, int sda, int scl, int d7,
                      int d6, int d5, int d4, int d3, int d2, int d1, int d0,
                      int vsync, int href, int pclk) {
  (void)pwdn;
  (void)reset;
  (void)xclk;
  (void)sda;
  (void)scl;
  (void)d7;
  (void)d6;
  (void)d5;
  (void)d4;
  (void)d3;
  (void)d2;
  (void)d1;
  (void)d0;
  (void)vsync;
  (void)href;
  (void)pclk;
  s_pins = 1;
  return 0;
}

int klin_cam_set_xclk_hz(int hz) {
  (void)hz;
  return 0;
}

int klin_cam_set_framesize(int framesize) {
  (void)framesize;
  return 0;
}

int klin_cam_set_jpeg_quality(int quality) {
  (void)quality;
  return 0;
}

int klin_cam_set_fb_count(int count) {
  (void)count;
  return 0;
}

int klin_cam_set_fb_in_psram(int enable) {
  (void)enable;
  return 0;
}

int klin_cam_init(void) {
  if (!s_pins) {
    return -1;
  }
  s_inited = 1;
  return 0;
}

int klin_cam_capture(uint8_t *out, int max_len) {
  if (!s_inited || out == 0 || max_len < 4) {
    return -1;
  }
  memcpy(out, s_fake, 4);
  return 4;
}

int klin_cam_width(void) { return 320; }

int klin_cam_height(void) { return 240; }

int klin_cam_last_len(void) { return 4; }

int klin_cam_stop(void) {
  s_inited = 0;
  s_pins = 0;
  return 0;
}

int klin_cam_jpeg_soft_max(void) { return KLIN_CAM_JPEG_SOFT_MAX; }
