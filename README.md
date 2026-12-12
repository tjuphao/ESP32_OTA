# ESP32 OTA updates with a KMR-1.8 SPI TFT display

A small PlatformIO project for updating an ESP32 over Wi-Fi (OTA, over the air) and following the update on a KMR-1.8 SPI TFT display (ST7735, 128×160). It runs on an ACEBOTT ESP32 Max V3.0 controller board (QA019).

| <a id="original-program"></a>1. Original program | 2. Updating over Wi-Fi | 3. Final result |
|:---:|:---:|:---:|
| ![Display showing Hello World, a green Wi-Fi icon and the IP address](documents/HelloWorld.png) | ![Display showing Hello World with a progress bar and the text Updating](documents/HelloWorldOTA.png) | ![Display showing Hello OTA, a green Wi-Fi icon and the IP address](documents/HelloOTA.png) |
| Uploaded over USB | The new firmware arrives over the air | The board restarts with the new firmware |

## Features

For an example of the display, see the photo [1. Original program](#original-program).

- Password-protected firmware updates over Wi-Fi, with a progress bar on the display
- Wi-Fi icon: green when connected, red and crossed out when not
- The board's IP address on the display, or the reason why Wi-Fi failed
- Wi-Fi details and passwords kept in one file that git ignores

## Hardware

- ACEBOTT ESP32 Max V3.0 controller board (QA019)
- KMR-1.8 SPI TFT display, 128×160, ST7735 driver
- Jumper wires
- Resistor of about 15 Ω for the backlight (recommended)
- USB cable for the first upload

### Wiring

| Display pin | ESP32 pin | Purpose |
|-------------|-----------|---------|
| VCC | 3.3V | Power |
| GND | GND | Ground |
| SCL | GPIO 22 | SPI clock |
| SDA | GPIO 21 | SPI data (MOSI) |
| CS | GPIO 5 | Chip select |
| A0 | GPIO 4 | Data/command |
| RST | GPIO 2 | Reset |
| LED+ | 5V / VIN | Backlight, preferably through a resistor of about 15 Ω |
| LED- | GND | Backlight ground |

Although the display labels its pins SCL and SDA, it uses SPI, not I2C. To use other GPIOs, change the `TFT_...` lines in [src/main/main_const.h](src/main/main_const.h).

## Getting started

You need [PlatformIO](https://platformio.org/), either as the VS Code extension or the command line tool. The required libraries are downloaded on the first build.

### 1. Add your Wi-Fi details

Download or clone this repository. Then copy `include/secrets.example.h` to `include/secrets.h` and fill in your own values:

```cpp
#define WIFI_SSID     "your-wifi-name"
#define WIFI_PASSWORD "your-wifi-password"
#define OTA_PASSWORD  "choose-an-ota-password"
```

The ESP32 only supports 2.4 GHz Wi-Fi. The OTA password can be anything you choose, but avoid quotes and backslashes.

### 2. Upload once over USB

The board needs this firmware before it can receive updates over Wi-Fi.

```sh
pio run -e esp32dev -t upload
```

The display shows "Hello World". Once Wi-Fi is connected, the icon turns green and the IP address appears at the bottom.

### 3. Update over Wi-Fi

With the computer and the board on the same network:

```sh
pio run -e esp32dev_ota -t upload
```

The display shows a progress bar, the board restarts, and the text changes to "Hello OTA". This shows that the new firmware arrived over Wi-Fi.

If `esp32-ota.local` is not found, use the IP address from the display:

```sh
pio run -e esp32dev_ota -t upload --upload-port <IP address>
```

## How it works

The same code is built in two PlatformIO environments:

| Environment | Upload | Display text |
|-------------|--------|--------------|
| `esp32dev` (default) | USB | Hello World |
| `esp32dev_ota` | Wi-Fi | Hello OTA |

```
├── include/
│   └── secrets.example.h   template for secrets.h
├── scripts/
│   └── ota_auth.py         passes the OTA password to the uploader
└── src/
    ├── main/               display, setup() and loop()
    │   ├── main.cpp
    │   ├── main_const.h    pins, wiring and display text
    │   └── wifi_icon.h     Wi-Fi icons
    └── ota/                Wi-Fi connection and OTA updates
        ├── ota.cpp
        ├── ota.h
        └── ota_const.h     hostname
```

The `ota` code does not use the display. It reports its status through two callbacks, so the folder can be reused in other Arduino projects for the ESP32, together with `secrets.h`:

```cpp
otaSetup( onStatus, onProgress );  // once, in setup()
otaLoop();                         // often, in loop()
```

Avoid long `delay()` calls in `loop()`, because the board can only accept an update while `otaLoop()` is running. Keep the OTA code in every firmware version, or the next update will have to go over USB.

## Troubleshooting

**Wi-Fi**

| Display | What to check |
|---------|---------------|
| `Not found (201)` | The network name, and that 2.4 GHz is turned on in the router |
| `Password? (15)`, `(202)` or `(204)` | The Wi-Fi password. If it is correct, try WPA2 or WPA2/WPA3 mixed mode in the router |
| `Wi-Fi error (...)` | Look up the number in the ESP-IDF [Wi-Fi reason codes](https://docs.espressif.com/projects/esp-idf/en/v4.4/esp32/api-guides/wifi.html#wi-fi-reason-code) |

Upload the firmware again after every change to `secrets.h`. If the board stays offline, press its reset button.

**OTA upload**

- **No response from device:** the board could not connect back to the computer. Allow PlatformIO's Python through the firewall. Guest networks often block this too.
- **Authentication failed:** the OTA password has changed since the last upload. Upload once over USB.

**USB upload**

- **Port is busy:** close the serial monitor.
- **Cannot connect:** hold the BOOT button while the upload starts.

**Display**

- **Dark screen:** check the LED+ and LED- wiring.
- **Backlight on, but no text:** check the CS, A0, RST, SCL and SDA wiring.
- **Wrong colors or stray pixels at the edges:** use `INITR_GREENTAB` or `INITR_REDTAB` instead of `INITR_BLACKTAB` in [src/main/main.cpp](src/main/main.cpp).

## Security

- Never commit `include/secrets.h` or share compiled firmware files. The firmware contains your Wi-Fi name and passwords.
- The OTA password stops others from updating the board, but the firmware is sent unencrypted. Only update over a network you trust.
- Verbose OTA uploads (`-v`) print the OTA password.

## License

This project is free to use, change and share under the [MIT License](LICENSE).

The Wi-Fi icons in `src/main/wifi_icon.h` are from Google's [Material Symbols](https://github.com/google/material-design-icons), licensed under the [Apache License 2.0](https://www.apache.org/licenses/LICENSE-2.0).
