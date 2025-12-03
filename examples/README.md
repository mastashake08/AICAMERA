# Examples — AI Camera + XIAO Sense S3

This folder contains three minimal example sketches that demonstrate using the `SSCMA` driver over different transports and lighting the on-board LED when a face (or any detection that emits bounding boxes) is found.

Prerequisites
- Ensure a model that outputs bounding boxes is installed on the XIAO Sense S3 (see Seeed SenseCraft AI docs).
- Ensure `platformio` is installed and the `platformio.ini` in the project root targets `seeed_xiao_esp32s3`.

Examples
- `i2c_led` — uses I2C (`Wire`) transport. This is the simplest wiring-free option when using the default I2C pins.
- `spi_led` — uses SPI transport. You must set correct `CS`, `SYNC`, and optional `RST` pins for your wiring.
- `uart_led` — uses a HardwareSerial (UART). You must set up the Serial1 pins if they differ from defaults.

How to try an example
Option A — quick copy (recommended):
1. Copy the example `main.cpp` you want into `src/main.cpp` (backup the existing file if needed).
2. Build and upload:
```bash
platformio run
platformio run -t upload -e seeed_xiao_esp32s3
platformio device monitor -e seeed_xiao_esp32s3 --baud 115200
```

Option B — use the example in-place (advanced):
- Some workflows use `examples/<name>/src` as separate project directories. If you prefer to build each example as its own project, copy the project `platformio.ini` and adjust paths accordingly.

Notes
- If `LED_BUILTIN` does not toggle on your board, change the `LED_PIN` constant in the example to the correct GPIO for the XIAO Sense S3 LED.
- Adjust SPI/Serial pins in the SPI/UART examples to match your wiring.
- If you see timeouts from `sscma.invoke()`, ensure power, wiring, and that a compatible model is loaded on the device.

Want me to set up these examples as standalone PlatformIO projects under `examples/` (so they can be built without copying)? I can do that if you prefer.
