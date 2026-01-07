#include "network.h"
#include "webserver.h"
#include "config.h"
#include <WiFi.h>

void startAPMode() {
  WiFi.mode(WIFI_AP);
  WiFi.softAP(DEFAULT_SSID, DEFAULT_PASS, 1, false, MAX_CLIENTS);
  IPAddress ip = WiFi.softAPIP();
  Serial.printf("Started AP '%s' on %s\n", DEFAULT_SSID, ip.toString().c_str());
}

void startStationMode(const char *ssid, const char *pass) {
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, pass);
  Serial.printf("Connecting to SSID '%s'...\n", ssid);
}
