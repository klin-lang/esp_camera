# Freenove ESP32-S3-WROOM CAM — JPEG QVGA capture

Requires ESP-IDF v5.x, PSRAM, and OV2640 (or compatible) on the Freenove DVP pinout.

```sh
make emit KLIN=/path/to/klin/bin/klin.dart
make build
make flash
```

`pins_freenove_s3()` is the default wiring in this example. Other boards: call `set_pins(...)` before `init`.
