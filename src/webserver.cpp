#include "webserver.h"
#include <WiFi.h>
#include <SPIFFS.h>
#include <ArduinoJson.h>
#include "config.h"
#include "esp_camera.h"
#include "deauth.h"
#include "eviltwin.h"
#include "scanner.h"
#include "mitm.h"
#include "mode_manager.h"

// Define server/ws/dnsServer here so modules provide the implementation.
AsyncWebServer server(WEB_PORT);
AsyncWebSocket ws("/ws");
DNSServer dnsServer;

// WebSocket keepalive
unsigned long lastPing = 0;
const unsigned long PING_INTERVAL = 10000;  // 10 seconds

void sendWebSocketPing() {
  if (millis() - lastPing > PING_INTERVAL) {
    ws.cleanupClients();  // Clean up disconnected clients
    // Send ping to all clients
    for (auto client : ws.getClients()) {
      if (client && client->status() == WS_CONNECTED) {
        client->ping();
      }
    }
    lastPing = millis();
  }
}

// Immediate ping without timer check (for critical keepalive)
void sendImmediatePing() {
  for (auto client : ws.getClients()) {
    if (client && client->status() == WS_CONNECTED) {
      client->ping();
    }
  }
}

void logMessage(const String &level, const String &message) {
  DynamicJsonDocument doc(256);
  doc["type"] = "log";
  doc["level"] = level;
  doc["message"] = message;
  doc["timestamp"] = millis();
  String json;
  serializeJson(doc, json);
  ws.textAll(json);
  Serial.println("[" + level + "] " + message);
}

void broadcastDeauthStats() {
  DynamicJsonDocument doc(256);
  doc["type"] = "deauth_stats";
  // placeholders; actual values are maintained in deauth module
  doc["packets_sent"] = 0;
  doc["active"] = false;
  String json;
  serializeJson(doc, json);
  ws.textAll(json);
}

void sendSystemStatus(AsyncWebSocketClient *client) {
  // Safety check - don't allocate during critical operations
  if (WiFi.status() != WL_CONNECTED && WiFi.getMode() != WIFI_MODE_AP) {
    return;  // Skip if WiFi in transitional state
  }
  
  DynamicJsonDocument doc(512);
  doc["type"] = "system_status";
  doc["heap_free"] = ESP.getFreeHeap();
  doc["uptime"] = millis() / 1000;
  doc["ip"] = WiFi.softAPIP().toString();
  String json;
  serializeJson(doc, json);
  if (client && client->status() == WS_CONNECTED) {
    client->text(json);
  } else {
    ws.textAll(json);
  }
}

void handleWebSocketCommand(uint8_t *data, size_t len, AsyncWebSocketClient *client) {
  DynamicJsonDocument doc(1024);
  DeserializationError error = deserializeJson(doc, data, len);
  if (error) {
    Serial.println("JSON parse error");
    return;
  }
  String cmd = doc["command"].as<String>();
  Serial.println("Command: " + cmd);

  if (cmd == "scan_networks") {
    logMessage("info", "Scanning networks...");
    sendImmediatePing();  // Immediate ping before scan
    // Start async scan (non-blocking) - reduced dwell time for faster scan
    WiFi.scanNetworks(true, false, false, 200);
    // When scan completes, scanner_broadcastNetworkList() can be called from loop
  }

  else if (cmd == "start_deauth") {
    String bssidStr = doc["params"]["bssid"].as<String>();
    String clientStr = doc["params"]["client"].as<String>();
    int channel = doc["params"]["channel"] | 1;
    unsigned long duration = doc["params"]["duration"] | 30;  // Duration in seconds
    duration = duration * 1000;  // Convert to milliseconds
    
    // Parse BSSID (router MAC)
    uint8_t bssid[6] = {0};
    sscanf(bssidStr.c_str(), "%hhx:%hhx:%hhx:%hhx:%hhx:%hhx",
           &bssid[0], &bssid[1], &bssid[2], &bssid[3], &bssid[4], &bssid[5]);
    
    // Parse client MAC (or use broadcast FF:FF:FF:FF:FF:FF)
    uint8_t client[6] = {0xFF,0xFF,0xFF,0xFF,0xFF,0xFF};
    if (clientStr.length() > 0 && clientStr != "FF:FF:FF:FF:FF:FF") {
      sscanf(clientStr.c_str(), "%hhx:%hhx:%hhx:%hhx:%hhx:%hhx",
             &client[0], &client[1], &client[2], &client[3], &client[4], &client[5]);
    }
    
    deauth_startAttack(bssid, client, channel, duration);
    
    String targetType = (clientStr == "FF:FF:FF:FF:FF:FF" || clientStr.length() == 0) ? "ALL clients" : clientStr;
    logMessage("info", "Deauth started for " + String(duration/1000) + "s - Target: " + targetType);
  }

  else if (cmd == "stop_deauth") {
    deauth_stopAttack();
    logMessage("info", "Requested deauth stop");
  }

  else if (cmd == "start_eviltwin") {
    String ssid = doc["params"]["ssid"].as<String>();
    String pass = doc["params"]["password"].as<String>();
    int channel = doc["params"]["channel"] | 1;
    bool hidden = doc["params"]["hidden"] | false;
    eviltwin_startAP(ssid, pass, channel, hidden);
    logMessage("info", "Requested evil twin start: " + ssid);
  }

  else if (cmd == "stop_eviltwin") {
    eviltwin_stopAP();
    logMessage("info", "Requested evil twin stop");
  }

  else if (cmd == "get_status") {
    sendSystemStatus(client);
  }

  // Commands that perform attacks are routed to other modules; webserver only forwards
}

void onWsEvent(AsyncWebSocket *serverPtr, AsyncWebSocketClient *client, AwsEventType type, void *arg, uint8_t *data, size_t len) {
  if (type == WS_EVT_CONNECT) {
    Serial.printf("WebSocket client #%u connected\n", client->id());
    logMessage("info", "WebSocket client connected");
    sendSystemStatus(client);
    // Send cached scan results immediately if available
    scanner_sendCachedResults(client);
  } else if (type == WS_EVT_DISCONNECT) {
    Serial.printf("WebSocket client #%u disconnected\n", client->id());
  } else if (type == WS_EVT_DATA) {
    handleWebSocketCommand(data, len, client);
  }
}

void setupWebServer() {
  // Serve index.html at root
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request) {
    if (!SPIFFS.exists("/index.html")) {
      request->send(200, "text/html", "<h1>SPIFFS OK but index.html missing</h1><p>File does not exist in SPIFFS</p>");
      return;
    }
    request->send(SPIFFS, "/index.html", "text/html");
  });
  
  server.serveStatic("/", SPIFFS, "/");
  ws.onEvent(onWsEvent);
  server.addHandler(&ws);

  // Camera stream endpoint - continuous MJPEG streaming
  server.on("/stream", HTTP_GET, [](AsyncWebServerRequest *request) {
    AsyncWebServerResponse *response = request->beginChunkedResponse(
      "multipart/x-mixed-replace; boundary=frame",
      [](uint8_t *buffer, size_t maxLen, size_t index) -> size_t {
        // Add small delay for stability (~30 FPS)
        static unsigned long lastFrame = 0;
        unsigned long now = millis();
        if (now - lastFrame < 33) {  // ~30 FPS
          delay(33 - (now - lastFrame));
        }
        lastFrame = millis();
        
        // Capture frame
        camera_fb_t *fb = esp_camera_fb_get();
        if (!fb) {
          Serial.println("Camera capture failed");
          delay(100);
          return RESPONSE_TRY_AGAIN;  // Try again on next callback
        }
        
        // Build the frame with headers
        String header = "--frame\r\nContent-Type: image/jpeg\r\nContent-Length: " + 
                       String(fb->len) + "\r\n\r\n";
        
        size_t totalSize = header.length() + fb->len + 2;  // +2 for \r\n
        
        if (totalSize > maxLen) {
          // Buffer too small, return frame and try again
          esp_camera_fb_return(fb);
          return RESPONSE_TRY_AGAIN;
        }
        
        // Copy header
        size_t len = 0;
        memcpy(buffer + len, header.c_str(), header.length());
        len += header.length();
        
        // Copy JPEG data
        memcpy(buffer + len, fb->buf, fb->len);
        len += fb->len;
        
        // Add boundary end
        buffer[len++] = '\r';
        buffer[len++] = '\n';
        
        esp_camera_fb_return(fb);
        
        // Continue streaming - return len to send next frame
        return len;
      }
    );
    request->send(response);
  });

  server.begin();
  Serial.println("Web server started");
}
