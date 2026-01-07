#ifndef PANDAV01_CONFIG_H
#define PANDAV01_CONFIG_H

// General configuration and safety guards
// WiFi Configuration - CONNECT TO YOUR PHONE HOTSPOT
// This allows ESP32 to be in STA mode = deauth attacks work!
#define CLIENT_SSID "panda"  // Change to your phone's hotspot name
#define CLIENT_PASS "panda1234"      // Change to your phone's hotspot password

// Fallback AP mode (if can't connect to phone)
#define DEFAULT_SSID "ESP32-CAM"
#define DEFAULT_PASS "panda1234"
#define WEB_PORT 80
#define DNS_PORT 53
#define MAX_CLIENTS 8
#define WDT_TIMEOUT 10

// Safety: compile-time guard to disable attack functionality.
// Set to 1 to disable deauth/mitm/evil-twin attack code at compile time.
#ifndef DISABLE_ATTACKS
#define DISABLE_ATTACKS 0
#endif

#endif // PANDAV01_CONFIG_H
