/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-12 tjuphao  Initial implementation */
/* 0.2      2026-12-12 tjuphao  Add Wi-Fi status icon  */
/* 0.3      2026-12-12 tjuphao  Use Wi-Fi icon bitmap  */
/*******************************************************/

#ifndef MAIN_CONST_H
#define MAIN_CONST_H

/* Hardware configuration and wiring information
KMR-1.8 display (ST7735, 128x160) to ACEBOTT ESP32 Max V3.0

LED-     GND
LED+     5V / VIN (preferably through a resistor of about 15 Ohm)
SCL      22
SDA      21
CS       5
A0       4
RST      2
VCC      3.3V
GND      GND
*/
#define TFT_CS     5
#define TFT_RST    2
#define TFT_DC     4
#define TFT_SCLK   22
#define TFT_MOSI   21

// Wi-Fi icon in the top right corner, the image is in wifi_icon.h
#define WIFI_ICON_WIDTH   32
#define WIFI_ICON_HEIGHT  32
#define WIFI_ICON_X       92
#define WIFI_ICON_Y       4

// OTA_BUILD is set by the esp32dev_ota environment in platformio.ini
#ifdef OTA_BUILD
#define HELLO_LINE_2 "OTA"
#else
#define HELLO_LINE_2 "World"
#endif

#endif // MAIN_CONST_H