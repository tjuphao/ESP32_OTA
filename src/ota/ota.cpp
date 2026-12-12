/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-12 tjuphao  Initial revision       */
/* 0.2      2026-12-12 tjuphao  Show Wi-Fi fail reason */
/*******************************************************/
#include "ota.h"
#include "ota_const.h"

#include <Arduino.h>
#include <WiFi.h>
#include <ArduinoOTA.h>

#include "secrets.h"

namespace
{
	OtaStatusCallback statusCallback = nullptr;
	OtaProgressCallback progressCallback = nullptr;

	// Why the last connection attempt failed, 0 if there is no failure.
	// Written by the Wi-Fi task, shown by otaLoop().
	volatile uint8_t failReason = 0;

	void onWifiDisconnected( WiFiEvent_t event, WiFiEventInfo_t info )
	{
		const uint8_t reason = info.wifi_sta_disconnected.reason;
		// ASSOC_LEAVE only means that the ESP32 itself disconnected before a retry.
		if( reason != WIFI_REASON_ASSOC_LEAVE )
		{
			failReason = reason;
		}
	}

	// The number is the wifi_err_reason_t code from the ESP32 Wi-Fi driver.
	void showFailReason( uint8_t reason )
	{
		const char *name = "Wi-Fi error";
		switch( reason )
		{
			case WIFI_REASON_NO_AP_FOUND:
				name = "Not found";
				break;
			case WIFI_REASON_AUTH_FAIL:
			case WIFI_REASON_4WAY_HANDSHAKE_TIMEOUT:
			case WIFI_REASON_HANDSHAKE_TIMEOUT:
				name = "Password?";
				break;
			default:
				break;
		}

		char text[22];
		snprintf( text, sizeof( text ), "%s (%u)", name, static_cast<unsigned>( reason ) );
		statusCallback( OtaState::Connecting, text );
	}

	void startOtaService()
	{
		ArduinoOTA.setHostname( OTA_HOSTNAME );
		ArduinoOTA.setPassword( OTA_PASSWORD );

		ArduinoOTA.onStart( []()
		{
			statusCallback( OtaState::Updating, "Updating..." );
		} );
		ArduinoOTA.onProgress( []( unsigned int done, unsigned int total )
		{
			progressCallback( done / ( total / 100 + 1 ) );
		} );
		ArduinoOTA.onEnd( []()
		{
			statusCallback( OtaState::Restarting, "Restarting..." );
		} );
		ArduinoOTA.onError( []( ota_error_t error )
		{
			char text[20];
			snprintf( text, sizeof( text ), "OTA error %u", static_cast<unsigned>( error ) );
			statusCallback( OtaState::Error, text );
		} );

		ArduinoOTA.begin();
	}
}

void otaSetup( OtaStatusCallback onStatus, OtaProgressCallback onProgress )
{
	statusCallback = onStatus;
	progressCallback = onProgress;

	statusCallback( OtaState::Connecting, "Wi-Fi connecting..." );
	WiFi.onEvent( onWifiDisconnected, ARDUINO_EVENT_WIFI_STA_DISCONNECTED );
	WiFi.mode( WIFI_STA );
	WiFi.setHostname( OTA_HOSTNAME );
	WiFi.begin( WIFI_SSID, WIFI_PASSWORD );
}

void otaLoop()
{
	static bool wasConnected = false;
	static bool otaStarted = false;
	static uint8_t shownReason = 0;

	const bool connected = WiFi.status() == WL_CONNECTED;
	if( connected != wasConnected )
	{
		wasConnected = connected;
		failReason = 0;
		shownReason = 0;
		if( connected )
		{
			statusCallback( OtaState::Ready, WiFi.localIP().toString().c_str() );
			if( !otaStarted )
			{
				startOtaService();
				otaStarted = true;
			}
		}
		else
		{
			// The ESP32 reconnects by itself.
			statusCallback( OtaState::Connecting, "Wi-Fi connecting..." );
		}
	}

	const uint8_t reason = failReason;
	if( !connected && reason != shownReason )
	{
		shownReason = reason;
		showFailReason( reason );
	}

	if( otaStarted )
	{
		ArduinoOTA.handle();
	}
}
