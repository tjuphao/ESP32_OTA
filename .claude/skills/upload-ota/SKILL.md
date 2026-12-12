---
name: upload-ota
description: Build and upload the "Hello OTA" firmware to the ESP32 over Wi-Fi.
argument-hint: "[IP address]"
disable-model-invocation: true
---

Optional IP address from the user: $ARGUMENTS

1. Upload. Never add `-v`, because it prints the OTA password.

   ```sh
   ~/.platformio/penv/Scripts/pio.exe run -e esp32dev_ota -t upload
   ```

   If an IP address was given, add `--upload-port <IP address>`.

2. On success, tell the user to expect "Hello OTA" on the display after the restart.

If the upload fails:
- Host not found: ask for the IP address shown on the display and retry with `--upload-port`.
- No response: the PC and board must be on the same network, and Windows Firewall must allow Python on private networks.
- Authentication failed: the OTA password changed since the last upload. Upload once over USB with `/upload-usb`.
