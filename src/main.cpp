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

#include "config.h"
#include "deauth.h"
#include "eviltwin.h"
#include "scanner.h"
#include "webserver.h"
#include "mitm.h"
#include "mode_manager.h"

// Button and LED for mode switching
// NOTE: GPIO 0 conflicts with camera XCLK, so using GPIO 12 instead
#define BUTTON_PIN 12     // GPIO 12 (free pin on most ESP32-CAM boards)
#define LED_PIN 4         // Flash LED (built-in)
#define DEBOUNCE_MS 200
#define LONG_PRESS_MS 500

unsigned long lastButtonTime = 0;
bool lastButtonState = HIGH;
bool buttonPressed = false;

void flashLED(int times, int delayMs = 100) {
    for (int i = 0; i < times; i++) {
        digitalWrite(LED_PIN, HIGH);
        delay(delayMs);
        digitalWrite(LED_PIN, LOW);
        if (i < times - 1) delay(delayMs);
    }
}

void handleButtonPress() {
    if (millis() - lastButtonTime < DEBOUNCE_MS) return;
    lastButtonTime = millis();
    
    SystemMode currentMode = mode_getCurrentMode();
    
    if (currentMode == MODE_AP) {
        Serial.println("🔴 Button pressed: Switching to ATTACK MODE");
        flashLED(3, 150);  // 3 fast flashes
        
        // Configure attack (enable all by default)
        AttackConfig config;
        config.attackDuration = 60;  // 60 seconds default
        config.deauthEnabled = true;
        config.mitmEnabled = false;
        config.monitoringEnabled = true;
        config.targetSSID = "";
        config.targetBSSID = "";
        config.targetChannel = 0;
        mode_setAttackConfig(config);
        
        mode_switchTo(MODE_ATTACK);
        Serial.println("⚔️ ATTACK MODE ACTIVE - Web interface disabled");
    } else {
        Serial.println("🟢 Button pressed: Switching to AP MODE");
        flashLED(2, 300);  // 2 slow flashes
        mode_switchTo(MODE_AP);
        Serial.println("📡 AP MODE ACTIVE - Web interface enabled");
    }
}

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
  config.frame_size = FRAMESIZE_QVGA;  // 320x240 for faster streaming
  config.jpeg_quality = 15;  // Lower quality = higher FPS
  config.fb_count = 2;
  config.grab_mode = CAMERA_GRAB_LATEST;  // Always get latest frame
  
  esp_err_t err = esp_camera_init(&config);
  if (err != ESP_OK) {
    Serial.printf("Camera init failed: 0x%x\n", err);
    return false;
  }
  
  // Optimize sensor settings for speed
  sensor_t * s = esp_camera_sensor_get();
  if (s) {
    s->set_framesize(s, FRAMESIZE_QVGA);  // 320x240
    s->set_quality(s, 15);  // 0-63, lower = better quality but slower
    s->set_brightness(s, 0);
    s->set_contrast(s, 0);
    s->set_saturation(s, 0);
    s->set_special_effect(s, 0);
    s->set_whitebal(s, 1);
    s->set_awb_gain(s, 1);
    s->set_wb_mode(s, 0);
    s->set_exposure_ctrl(s, 1);
    s->set_aec2(s, 0);
    s->set_ae_level(s, 0);
    s->set_aec_value(s, 300);
    s->set_gain_ctrl(s, 1);
    s->set_agc_gain(s, 0);
    s->set_gainceiling(s, (gainceiling_t)0);
    s->set_bpc(s, 0);
    s->set_wpc(s, 1);
    s->set_raw_gma(s, 1);
    s->set_lenc(s, 1);
    s->set_hmirror(s, 0);
    s->set_vflip(s, 0);
    s->set_dcw(s, 1);
    s->set_colorbar(s, 0);
  }
  
  Serial.println("Camera initialized");
  return true;
}

// ============= SETUP =============
void setup() {
  Serial.begin(115200);
  Serial.println("\n\nESP32 Pentest Suite v2.0 (Button Control)\n");

  // Setup button and LED
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  
  // Boot indication - 1 long flash
  flashLED(1, 500);
  
  Serial.println("Button control: Press GPIO 12 button or send 'MODE' via serial");
  
  // Initialize SPIFFS
  if (!SPIFFS.begin(true)) {
    Serial.println("SPIFFS mount failed");
    return;
  }
  Serial.println("SPIFFS mounted");

  // Setup watchdog
  esp_task_wdt_init(WDT_TIMEOUT, true);
  esp_task_wdt_add(NULL);

  // Initialize mode manager
  mode_init();
  mitm_init();

  // Connect to phone hotspot (STA mode = deauth works!)
  Serial.println("\n=== CONNECTING TO PHONE HOTSPOT ===");
  Serial.printf("SSID: %s\n", CLIENT_SSID);
  
  WiFi.mode(WIFI_STA);
  WiFi.begin(CLIENT_SSID, CLIENT_PASS);
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n✅ CONNECTED TO PHONE HOTSPOT!");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
    Serial.println("Access web interface at: http://" + WiFi.localIP().toString());
    Serial.println("\n⚔️ STA MODE = DEAUTH ATTACKS ENABLED!");
    flashLED(3, 200);  // 3 flashes = success
  } else {
    Serial.println("\n❌ Failed to connect to phone hotspot!");
    Serial.println("Starting fallback AP mode...");
    WiFi.mode(WIFI_AP);
    WiFi.softAP(DEFAULT_SSID, DEFAULT_PASS);
    Serial.printf("AP Mode: %s\n", DEFAULT_SSID);
    Serial.printf("IP: %s\n", WiFi.softAPIP().toString().c_str());
    flashLED(5, 100);  // 5 fast flashes = fallback mode
  }

  // Initialize camera
  if (initCamera()) {
    Serial.println("Camera ready");
  } else {
    Serial.println("Camera init failed - continuing without camera");
  }

  // Setup web server (implemented in src/webserver.cpp)
  setupWebServer();

  // Start first network scan (async, faster)
  WiFi.scanNetworks(true, false, false, 200);

  Serial.println("\n=== SYSTEM READY ===");
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("Mode: STA (Connected to phone)");
    Serial.println("Web interface: http://" + WiFi.localIP().toString());
    Serial.println("⚔️ DEAUTH ATTACKS: READY");
  } else {
    Serial.println("Mode: AP (Fallback)");
    Serial.println("Web interface: http://" + WiFi.softAPIP().toString());
    Serial.println("⚠️ DEAUTH ATTACKS: DISABLED (AP mode)");
  }
  Serial.println("====================\n");
}

// ============= LOOP =============
void loop() {
  esp_task_wdt_reset();
  
  // DNS server processing (will be active only if DNS server started by eviltwin)
  dnsServer.processNextRequest();

  // Check for scan completion
  static unsigned long lastScan = 0;
  static unsigned long lastScanComplete = 0;
  static unsigned long lastScanPing = 0;
  static bool scanInProgress = false;
  int n = WiFi.scanComplete();
  
  if (n == WIFI_SCAN_RUNNING) {
    // Scan in progress - send IMMEDIATE keepalive every 1 second
    if (!scanInProgress) {
      scanInProgress = true;
      lastScanPing = millis();
    }
    if (millis() - lastScanPing > 1000) {
      sendImmediatePing();  // Immediate ping to prevent timeout
      lastScanPing = millis();
    }
  } else if (n >= 0) {
    // Scan completed
    if (scanInProgress) {
      scanInProgress = false;
      scanner_broadcastNetworkList();
      lastScanComplete = millis();
    }
    // Start new scan after 10 seconds from last completion
    if (millis() - lastScanComplete > 10000) {
      WiFi.scanNetworks(true, false, false, 200);
      lastScanComplete = millis();
    }
  }

  // System status update - reduced frequency
  static unsigned long lastStatus = 0;
  if (millis() - lastStatus > 10000) {  // Every 10 seconds
    // Don't send status during deauth attack (WiFi disconnected)
    if (!deauth_isActive()) {
      sendSystemStatus(nullptr);
    }
    lastStatus = millis();
  }
  
  // WebSocket keepalive
  sendWebSocketPing();
  
  // Deauth handling (works in STA mode!)
  if (deauth_isActive()) {
    // Check if attack duration expired
    if (deauth_shouldAutoStop()) {
      Serial.println("⏰ Attack duration expired - auto-stopping...");
      deauth_stopAttack();
    } else {
      // Send frames rapidly - no delay needed, send as fast as possible
      deauth_sendFrame();
    }
  } else {
    delay(1);  // Small delay when not attacking
  }
}
