#include "scanner.h"
#include <WiFi.h>
#include <ArduinoJson.h>
#include "webserver.h"

// Cache last scan results
static String lastScanResults = "";
static unsigned long lastScanTime = 0;

void scanner_broadcastNetworkList() {
  int n = WiFi.scanComplete();
  if (n == WIFI_SCAN_RUNNING) {
    // Scan still in progress, don't block
    return;
  }
  if (n < 0) {
    // Scan failed or not started
    Serial.printf("Scan status: %d\n", n);
    return;
  }

  DynamicJsonDocument doc(4096);
  doc["type"] = "scan_result";
  JsonArray networks = doc.createNestedArray("networks");

  for (int i = 0; i < n; i++) {
    JsonObject net = networks.createNestedObject();
    net["ssid"] = WiFi.SSID(i);
    net["channel"] = WiFi.channel(i);
    net["rssi"] = WiFi.RSSI(i);
    
    // Add BSSID for targeting
    String bssid = WiFi.BSSIDstr(i);
    net["bssid"] = bssid;

    uint8_t encType = WiFi.encryptionType(i);
    switch(encType) {
      case WIFI_AUTH_OPEN: net["encryption"] = "Open"; break;
      case WIFI_AUTH_WEP: net["encryption"] = "WEP"; break;
      case WIFI_AUTH_WPA_PSK: net["encryption"] = "WPA"; break;
      case WIFI_AUTH_WPA2_PSK: net["encryption"] = "WPA2"; break;
      case WIFI_AUTH_WPA_WPA2_PSK: net["encryption"] = "WPA/WPA2"; break;
      default: net["encryption"] = "Unknown";
    }
  }

  String json;
  serializeJson(doc, json);
  
  // Cache results for clients that reconnect
  lastScanResults = json;
  lastScanTime = millis();
  
  Serial.printf("\n=== SCAN BROADCAST ===");
  Serial.printf("\nNetworks found: %d", n);
  Serial.printf("\nJSON size: %d bytes", json.length());
  Serial.printf("\nWebSocket clients: %d", ws.count());
  Serial.printf("\nJSON preview: %.100s...\n", json.c_str());
  
  if (ws.count() > 0) {
    ws.textAll(json);
    Serial.println("✅ Broadcast sent to all clients");
  } else {
    Serial.println("⚠️ No clients - results cached for next connection");
  }
  
  WiFi.scanDelete();
  Serial.println("=====================\n");
}

// Send cached scan results to newly connected client
void scanner_sendCachedResults(AsyncWebSocketClient *client) {
  if (lastScanResults.length() > 0 && client) {
    Serial.printf("📤 Sending cached scan results to client #%u\n", client->id());
    client->text(lastScanResults);
  }
}
