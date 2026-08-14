# esp_camera

Thin **ESP-IDF esp32-camera** bindings for [Klin](https://github.com/klin-lang/klin).

Camera is a **DVP / LCD_CAM + sensor driver** stack — not MMIO Pin toys.
Does **not** belong in [`machine_esp`](https://github.com/klin-lang/machine_esp).
Sibling of [`esp_wifi`](https://github.com/klin-lang/esp_wifi) /
[`esp_eth`](https://github.com/klin-lang/esp_eth) /
[`esp_ble`](https://github.com/klin-lang/esp_ble) /
[`esp_usb`](https://github.com/klin-lang/esp_usb).

C engine = [`espressif/esp32-camera`](https://components.espressif.com/components/espressif/esp32-camera).
Klin is a thin FFI client.

## Status (`@v0.1.0`)

| API | Notes |
|---|---|
| `set_pins` / `pins_freenove_s3` / `pins_ai_thinker` | Before `init` |
| `set_framesize` / `set_jpeg_quality` / `set_xclk_hz` / `set_fb_*` | Before `init` |
| `init` | Detect sensor + IDF FB/DMA |
| `capture` | Copy one JPEG into **caller** buffer |
| `width` / `height` / `last_len` | Last frame metadata |
| `stop` | `esp_camera_deinit` |
| CSI / RGB565 stream / HTTP MJPEG | **Out of scope** (later tags) |

`version()` → `1`. Default: JPEG **QVGA**, quality **12**, **1** FB in **PSRAM**.

## Requirements

- Klin compiler
- ESP-IDF **v5.x** + component `espressif/esp32-camera`
- SoC with camera support (ESP32 / S2 / **S3**)
- PSRAM recommended for VGA+

## Usage

```klin
import "github/klin-lang/esp_camera" cam

@[cexport, codename("klin_app_main")]
fn app() {
  let mut e = cam.pins_freenove_s3()
  if e != cam.err_ok() {
    return
  }
  e = cam.set_framesize(cam.framesize_qvga())
  if e != cam.err_ok() {
    return
  }
  e = cam.init()
  if e != cam.err_ok() {
    return
  }
  let mut buf: [65536]u8
  let n = cam.capture(cast(*mut u8, &buf[0]), cam.jpeg_soft_max())
  if n < 1 {
    return
  }
  let _w = cam.width()
  let _h = cam.height()
}
```

```sh
klin get github/klin-lang/esp_camera@v0.1.0
```

## Contract

- No Klin GC / hidden heap — JPEG lands in **your** buffer.
- Driver frame buffers / DMA are **IDF / esp32-camera contracts** (PSRAM or DRAM).
- Oversized frame → `capture` returns `ESP_ERR_NO_MEM`; `last_len()` has the size.
- Pins / framesize / quality only **before** `init`.
- Errors are `i32` (0 = OK).
