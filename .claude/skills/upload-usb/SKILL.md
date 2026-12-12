---
name: upload-usb
description: Build and upload the "Hello World" firmware to the ESP32 over USB.
disable-model-invocation: true
---

1. Check that the board is connected:

   ```sh
   ~/.platformio/penv/Scripts/pio.exe device list
   ```

   If no USB serial port is listed, stop and ask the user to connect the board.

2. Upload:

   ```sh
   ~/.platformio/penv/Scripts/pio.exe run -e esp32dev -t upload
   ```

3. On success, tell the user to expect "Hello World" and then the IP address on the display.

If the upload fails:
- Port busy or access denied: ask the user to close the serial monitor.
- Cannot connect: ask the user to hold the BOOT button while the upload starts.
