/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-12 tjuphao  Initial implementation */
/*******************************************************/

#pragma once

#include <stdint.h>

// Wi-Fi connection and over-the-air updates.
// Does not know about the display: it reports what happens through callbacks.

enum class OtaState
{
	Connecting, // waiting for Wi-Fi
	Ready,      // connected, text is the IP address
	Updating,   // receiving new firmware
	Restarting, // update complete, about to restart
	Error       // update failed, the current firmware keeps running
};

typedef void ( *OtaStatusCallback )( OtaState state, const char *text );
typedef void ( *OtaProgressCallback )( uint8_t percent );

// Starts connecting to Wi-Fi. Call once from setup().
void otaSetup( OtaStatusCallback onStatus, OtaProgressCallback onProgress );

// Handles the connection and incoming updates. Call often from loop().
void otaLoop();
