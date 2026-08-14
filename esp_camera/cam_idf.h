/* Thin esp32-camera helpers for Klin — ESP-IDF v5.x + espressif/esp32-camera.
 * DVP JPEG capture (OV2640-class). CSI / RGB565 / streaming later.
 * Frame DMA buffers are IDF contracts; capture copies into caller buffers.
 */
#pragma once

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Documented soft cap for Klin examples (bytes). Capture still uses caller buf. */
#define KLIN_CAM_JPEG_SOFT_MAX 65536

int klin_cam_set_pins(int pwdn, int reset, int xclk, int sda, int scl,
                      int d7, int d6, int d5, int d4, int d3, int d2, int d1,
                      int d0, int vsync, int href, int pclk);
int klin_cam_set_xclk_hz(int hz);
int klin_cam_set_framesize(int framesize);
int klin_cam_set_jpeg_quality(int quality);
int klin_cam_set_fb_count(int count);
int klin_cam_set_fb_in_psram(int enable);

int klin_cam_init(void);
/** Copy one JPEG frame into `out`. Returns length, or negative on error.
 *  If frame > max_len → ESP_ERR_NO_MEM (-1 style: -(0x101) not used; return -5).
 */
int klin_cam_capture(uint8_t *out, int max_len);
int klin_cam_width(void);
int klin_cam_height(void);
int klin_cam_last_len(void);
int klin_cam_stop(void);
int klin_cam_jpeg_soft_max(void);

#ifdef __cplusplus
}
#endif
