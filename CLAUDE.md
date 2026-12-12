# ESP32_OTA

PlatformIO/Arduino firmware for an ACEBOTT ESP32 Max V3.0 board with a KMR-1.8 SPI display (ST7735, 128x160). It shows a greeting and accepts firmware updates over Wi-Fi (ArduinoOTA).

## Layout

- `src/main/`: display code, `setup()` and `loop()`. Pins, wiring and display text are in `main_const.h`.
- `src/ota/`: Wi-Fi and OTA. It must not use the display; it reports to `main` through the callbacks in `ota.h`. The hostname is in `ota_const.h`.
- `include/secrets.h`: Wi-Fi and OTA passwords, ignored by git. Never read, print or commit it. `include/secrets.example.h` is the template.
- `scripts/ota_auth.py`: passes `OTA_PASSWORD` to the OTA uploader.

## Build environments

| Environment | Upload | Display text |
|---|---|---|
| `esp32dev` (default) | USB | Hello World |
| `esp32dev_ota` | Wi-Fi | Hello OTA |

`pio` is not on PATH. Use `~/.platformio/penv/Scripts/pio.exe`.

Build both environments after every code change:

```sh
~/.platformio/penv/Scripts/pio.exe run -e esp32dev -e esp32dev_ota
```

## Rules

- Put `#define` constants in the folder's `*_const.h`, not in `.cpp` files.
- `OTA_HOSTNAME` and `upload_port` in `platformio.ini` must match.
- Keep `loop()` free of long delays: `otaLoop()` must run often.
- Upload to the board only when the user asks.
- Do not use verbose upload output (`-v`) or `-t envdump` with `esp32dev_ota`: both print the OTA password.
