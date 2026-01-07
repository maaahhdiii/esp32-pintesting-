/*
 * ESP32-CAM PENETRATION TESTING SUITE v1.0 (modular)
 * Main sketch adapted to call modular implementations in src/
 * NOTE: Attack functionality remains guarded by DISABLE_ATTACKS in src/config.h
 */

#include <WiFi.h>
#include <ESPAsyncWebServer.h>
#include <AsyncTCP.h>
#include <SPIFFS.h>
#include <ArduinoJson.h>
#include <DNSServer.h>
#include "esp_wifi.h"
#include "esp_camera.h"
#include "esp_task_wdt.h"

#include "src/config.h"
#include "src/deauth.h"
#include "src/eviltwin.h"
#include "src/scanner.h"
#include "src/webserver.h"

// Camera Pins (AI-Thinker ESP32-CAM)
#define PWDN_GPIO_NUM     32
#define RESET_GPIO_NUM    -1
#define XCLK_GPIO_NUM      0
#define SIOD_GPIO_NUM     26
#define SIOC_GPIO_NUM     27
#define Y9_GPIO_NUM       35
#define Y8_GPIO_NUM       34
#define Y7_GPIO_NUM       39
#define Y6_GPIO_NUM       36
#define Y5_GPIO_NUM       21
#define Y4_GPIO_NUM       19
#define Y3_GPIO_NUM       18
#define Y2_GPIO_NUM        5
#define VSYNC_GPIO_NUM    25
#define HREF_GPIO_NUM     23
#define PCLK_GPIO_NUM     22

// Camera initialization (kept from original)
bool initCamera() {
  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = Y2_GPIO_NUM;
  config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM;
  config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM;
  config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM;
  config.pin_d7 = Y9_GPIO_NUM;
  config.pin_xclk = XCLK_GPIO_NUM;
  config.pin_pclk = PCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM;
  config.pin_href = HREF_GPIO_NUM;
  config.pin_sscb_sda = SIOD_GPIO_NUM;
  config.pin_sscb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;
  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;
  config.frame_size = FRAMESIZE_VGA;
  config.jpeg_quality = 12;
  config.fb_count = 2;
  
  esp_err_t err = esp_camera_init(&config);
  if (err != ESP_OK) {
    Serial.printf("Camera init failed: 0x%x\n", err);
    return false;
  }
  
  Serial.println("Camera initialized");
  return true;
}

// ============= SETUP =============
void setup() {
  Serial.begin(115200);
  Serial.println("\n\nESP32 Pentest Suite (modular)\n");

  // Initialize SPIFFS
  if (!SPIFFS.begin(true)) {
    Serial.println("SPIFFS mount failed");
    return;
  }
  Serial.println("SPIFFS mounted");
  
  // List SPIFFS contents for debugging
  File root = SPIFFS.open("/");
  File file = root.openNextFile();
  Serial.println("=== SPIFFS Contents ===");
  while(file) {
    Serial.print("  File: ");
    Serial.print(file.name());
    Serial.print(" Size: ");
    Serial.println(file.size());
    file = root.openNextFile();
  }
  Serial.println("=======================");

  // Setup watchdog (new ESP32 core API)
  esp_task_wdt_config_t wdt_config = {
    .timeout_ms = WDT_TIMEOUT * 1000,
    .idle_core_mask = 0,
    .trigger_panic = true
  };
  esp_task_wdt_init(&wdt_config);
  esp_task_wdt_add(NULL);

  // Start WiFi in AP mode
  WiFi.mode(WIFI_AP_STA);
  WiFi.softAP(DEFAULT_SSID, DEFAULT_PASS);

  Serial.println("AP Started");
  Serial.print("IP: ");
  Serial.println(WiFi.softAPIP());
  Serial.print("SSID: ");
  Serial.println(DEFAULT_SSID);
  Serial.print("Password: ");
  Serial.println(DEFAULT_PASS);

  // Initialize camera
  if (initCamera()) {
    Serial.println("Camera ready");
  } else {
    Serial.println("Camera init failed - continuing without camera");
  }

  // Setup web server (implemented in src/webserver.cpp)
  setupWebServer();

  // Start first network scan
  WiFi.scanNetworks(true);

  Serial.println("\n=== SYSTEM READY ===");
  Serial.println("Connect to WiFi: " + String(DEFAULT_SSID));
  Serial.println("Open browser: http://" + WiFi.softAPIP().toString());
  Serial.println("====================\n");
}

// ============= LOOP =============
void loop() {
  esp_task_wdt_reset();

  // DNS server processing (will be active only if DNS server started by eviltwin)
  dnsServer.processNextRequest();

  // Deauth attack loop (module-controlled)
  if (deauth_isActive()) {
    deauth_sendFrame();
    delay(10);
  }

  // Check for scan completion
  int n = WiFi.scanComplete();
  if (n >= 0) {
    scanner_broadcastNetworkList();
    // Start new scan after 5 seconds
    static unsigned long lastScan = 0;
    if (millis() - lastScan > 5000) {
      WiFi.scanNetworks(true);
      lastScan = millis();
    }
  }

  // System status update
  static unsigned long lastStatus = 0;
  if (millis() - lastStatus > 5000) {
    sendSystemStatus(nullptr);
    lastStatus = millis();
  }

  delay(1);
}