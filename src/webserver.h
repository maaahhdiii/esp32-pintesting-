#ifndef PANDAV01_WEBSERVER_H
#define PANDAV01_WEBSERVER_H

#include <ESPAsyncWebServer.h>
#include <DNSServer.h>
#include <Arduino.h>
#include <Arduino.h>

extern AsyncWebServer server;
extern AsyncWebSocket ws;
extern DNSServer dnsServer;

void setupWebServer();
void sendSystemStatus(AsyncWebSocketClient *client);
void sendWebSocketPing();  // Keepalive
void sendImmediatePing();  // Immediate keepalive (bypasses timer)
void logMessage(const String &level, const String &message);
void broadcastDeauthStats();
void handleWebSocketCommand(uint8_t *data, size_t len, AsyncWebSocketClient *client);

#endif // PANDAV01_WEBSERVER_H
