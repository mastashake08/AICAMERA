<!-- Copied/created by AI assistant: focused, actionable guidance for coding agents -->
# Copilot instructions for AICAMERA

Purpose
- Short, focused guidance for AI coding agents to be productive in this repo.

Big picture
- Platform: PlatformIO/Arduino targeting `seeed_xiao_esp32s3` (see `platformio.ini`).
- This repo provides a hardware driver/library for Seeed Grove AI family implemented in C++ (`src/Seeed_Arduino_SSCMA.*`).
- Transport layers: I2C, SPI and UART are supported in the same driver via overloaded `begin()` methods. The driver chooses implementation based on which peripheral was initialized.
- Protocol: textual AT-like commands and framed JSON responses. Parser looks for RESPONSE_PREFIX `"\r{"` and RESPONSE_SUFFIX `"}\n"` in `Seeed_Arduino_SSCMA.cpp`.

Build / developer workflows
- Build locally: `platformio run` (from repo root).
- Upload to device: `platformio run -t upload -e seeed_xiao_esp32s3`.
- Serial monitor: `platformio device monitor -e seeed_xiao_esp32s3 --baud 115200` (adjust baud as needed).
- Libraries: put private libraries under `lib/` (see `lib/README`). PlatformIO's LDF auto-detects dependencies.

Project-specific conventions and patterns
- Do not target AVR: header explicitly errors on AVR platforms (`#if defined(__AVR__)`), so assume ESP32/ARM.
- Buffer sizing is macro-driven: `SSCMA_MAX_RX_SIZE`, `SSCMA_MAX_TX_SIZE` — default values differ for ESP32 vs others. Prefer changing macros where necessary rather than in many places.
- JSON handling: code uses `ArduinoJson`. There is a version-guard: if `ARDUINOJSON_VERSION_MAJOR == 7` a dynamic `JsonDocument` is used; otherwise a `StaticJsonDocument<2048>` is used. Be mindful when changing JSON code.
- Memory usage: the driver allocates `tx_buf` and `rx_buf` with `malloc/realloc`. Be careful with large default sizes (32KB on ESP32) and free/realloc behavior.
- Transport selection: the class has `_serial`, `_spi`, `_wire`. Methods like `write()`, `read()`, `available()` route to the active transport — keep changes compatible with this pattern.
- Command protocol: commands use `CMD_PREFIX "AT+"` and `CMD_SUFFIX "\r\n"`. Responses include `type`, `name`, `data` and `code` fields and are processed in `wait()` and `praser_event()`.

Key files to read first
- `platformio.ini` — build environment (`seeed_xiao_esp32s3`, Arduino framework).
- `src/Seeed_Arduino_SSCMA.h` — public API surface, macros and data structures.
- `src/Seeed_Arduino_SSCMA.cpp` — implementation: transport code, packet framing, JSON parsing, memory management.
- `lib/README` — explains how to add private libraries for this PlatformIO project.

Safe editing guidelines for agents
- Preserve public API: keep `SSCMA` public methods and their signatures unchanged unless updating all dependents.
- When changing buffer sizes, prefer adjusting macros in header instead of hardcoding values in functions.
- When modifying JSON usage, keep backward compatibility with both ArduinoJson v6/v7 guarded code.
- Avoid changing the framing protocol (RESPONSE_PREFIX/RESPONSE_SUFFIX) — tests/devices depend on exact bytes.
- If adding logging or debug prints, use conditional compilation or keep cost low for embedded environments.

Examples
- Build: `platformio run`
- Upload: `platformio run -t upload -e seeed_xiao_esp32s3`
- Quick code reference: the device is controlled using `SSCMA::invoke()`, `fetch()` and `praser_event()` reads `response["data"]`.

Questions for maintainers (ask user if unclear)
- Preferred default `SSCMA_MAX_RX_SIZE` on non-ESP32 targets?
- Any CI/automation beyond simple `platformio` CLI commands?

If something important is missing, tell me what to inspect next and I will refine this file.
