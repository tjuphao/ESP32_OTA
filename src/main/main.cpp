/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-12 tjuphao  Initial implementation */
/* 0.2      2026-12-12 tjuphao  Add Wi-Fi status icon  */
/* 0.3      2026-12-12 tjuphao  Use Wi-Fi icon bitmap  */
/*******************************************************/

#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <SPI.h>

#include "main_const.h"
#include "wifi_icon.h"
#include "ota/ota.h"

Adafruit_ST7735 tft = Adafruit_ST7735( TFT_CS, TFT_DC, TFT_MOSI, TFT_SCLK, TFT_RST );

// Green when Wi-Fi is connected, red and crossed out when it is not.
void showWifiIcon( bool connected )
{
	const uint8_t *bitmap = connected ? wifiIconBitmap : wifiOffIconBitmap;
	const uint16_t color = connected ? ST7735_GREEN : ST7735_RED;

	tft.fillRect( WIFI_ICON_X, WIFI_ICON_Y, WIFI_ICON_WIDTH, WIFI_ICON_HEIGHT, ST7735_BLACK );
	tft.drawBitmap( WIFI_ICON_X, WIFI_ICON_Y, bitmap, WIFI_ICON_WIDTH, WIFI_ICON_HEIGHT, color );
}

// Prints text horizontally centered, with its top edge at y.
void printCentered( const char *text, int16_t y, uint8_t size, uint16_t color )
{
	int16_t x1, y1;
	uint16_t w, h;

	tft.setTextSize( size );
	tft.setTextColor( color );
	tft.getTextBounds( text, 0, 0, &x1, &y1, &w, &h );
	tft.setCursor( ( tft.width() - w ) / 2, y );
	tft.print( text );
}

// Shows the OTA status on the small line at the bottom of the screen.
void showOtaStatus( OtaState state, const char *text )
{
	uint16_t color = ST7735_YELLOW;
	if( state == OtaState::Ready )
	{
		color = ST7735_WHITE;
	}
	else if( state == OtaState::Error )
	{
		color = ST7735_RED;
	}

	tft.fillRect( 0, 140, tft.width(), 8, ST7735_BLACK );
	printCentered( text, 140, 1, color );
	Serial.println( text );

	// The other states do not change the Wi-Fi connection.
	if( state == OtaState::Ready )
	{
		showWifiIcon( true );
	}
	else if( state == OtaState::Connecting )
	{
		showWifiIcon( false );
	}

	// Progress bar frame: drawn when an update starts, removed if it fails.
	if( state == OtaState::Updating )
	{
		tft.drawRect( 13, 122, 102, 10, ST7735_WHITE );
	}
	else if( state == OtaState::Error )
	{
		tft.fillRect( 13, 122, 102, 10, ST7735_BLACK );
	}
}

void showOtaProgress( uint8_t percent )
{
	tft.fillRect( 14, 123, percent, 8, ST7735_GREEN );
}

void setup()
{
	Serial.begin( 115200 );

	tft.initR( INITR_BLACKTAB );
	tft.setTextWrap( false );
	tft.fillScreen( ST7735_BLACK );

	// Two lines: "Hello World" at this size is wider than the 128 px screen.
	printCentered( "Hello", 52, 3, ST7735_GREEN );
	printCentered( HELLO_LINE_2, 84, 3, ST7735_GREEN );
	Serial.println( "Hello " HELLO_LINE_2 );

	otaSetup( showOtaStatus, showOtaProgress );
}

void loop()
{
	otaLoop();
	delay( 10 );
}
