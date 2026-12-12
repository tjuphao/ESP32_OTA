---
name: build
description: Build the ESP32_OTA firmware for USB and OTA and report errors and memory use. Use after code changes or when asked to build or compile.
---

1. Run exactly this from the project root, with a timeout of 10 minutes:

   ```sh
   ~/.platformio/penv/Scripts/pio.exe run -e esp32dev -e esp32dev_ota
   ```

2. If it fails, show the first compiler error with its file and line, and fix it if it comes from the current change.
3. If it succeeds, report that both environments built, plus the RAM and Flash use. Warn if Flash is above 90%.

Do not upload.
