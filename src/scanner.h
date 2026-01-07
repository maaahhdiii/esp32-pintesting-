#pragma once

#include <ESPAsyncWebServer.h>

void scanner_broadcastNetworkList();
void scanner_sendCachedResults(AsyncWebSocketClient *client);
