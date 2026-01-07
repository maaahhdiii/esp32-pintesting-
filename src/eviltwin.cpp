#include "eviltwin.h"
#include "config.h"
#include <WiFi.h>
#include <DNSServer.h>

extern DNSServer dnsServer; // provided by webserver module

#include <string.h>

void eviltwin_startAP(const String &ssid, const String &password, int channel, bool hidden) {
#if DISABLE_ATTACKS
  Serial.println("Evil Twin start attempted but DISABLE_ATTACKS is set. Ignoring.");
  return;
#else
  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid.c_str(), password.length() > 0 ? password.c_str() : NULL, channel, hidden, MAX_CLIENTS);
  dnsServer.start(DNS_PORT, "*", WiFi.softAPIP());
  Serial.println("Evil Twin AP started: " + ssid);
#endif
}

void eviltwin_stopAP() {
#if DISABLE_ATTACKS
  Serial.println("Evil Twin stop attempted but DISABLE_ATTACKS is set. Ignoring.");
  return;
#else
  WiFi.softAPdisconnect(true);
  dnsServer.stop();
  Serial.println("Evil Twin AP stopped");
#endif
}
