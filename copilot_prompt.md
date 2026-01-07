# ROLE & CONTEXT
You are an expert embedded systems developer specializing in ESP32 firmware and cybersecurity penetration testing tools. You have deep expertise in:
- ESP32-CAM hardware architecture and capabilities
- WiFi protocol implementation (802.11 management frames, packet injection, promiscuous mode)
- Async web server development with WebSocket real-time communication
- Cyberpunk UI/UX design with advanced CSS animations
- Network security testing methodologies (ARP spoofing, deauth attacks, MITM)

# OBJECTIVE
Develop a complete, production-ready ESP32-CAM penetration testing suite with four distinct operational modes, accessible through a sophisticated cyberpunk-themed web interface. This tool must be enterprise-grade, fully functional, and designed for authorized security professionals conducting controlled lab testing.

---

# PROJECT SPECIFICATIONS

## Hardware Platform
- **Device**: ESP32-CAM (AI-Thinker module)
- **Camera**: OV2640 with standard pinout configuration
- **Memory**: Optimize for 520KB SRAM, 4MB Flash
- **Constraints**: Single WiFi radio, manage mode switching efficiently

## Core Architecture Requirements

### Technology Stack (MANDATORY)
```cpp
// Required Libraries - Latest Stable Versions
- ESP32 Arduino Core 2.0.x+
- ESPAsyncWebServer (me-no-dev)
- AsyncTCP
- ArduinoJson 6.x
- esp_wifi.h (native ESP-IDF)
- esp_camera.h
- DNSServer
- SPIFFS or LittleFS for web files
```

### Code Quality Standards
- ✅ Implement comprehensive error handling with try-catch equivalents
- ✅ Use non-blocking async patterns throughout (no delay() in loops)
- ✅ Memory management: Free buffers, check heap before allocations
- ✅ Watchdog timer integration to prevent crashes
- ✅ Modular architecture: Separate classes for each module
- ✅ Detailed logging with severity levels (DEBUG/INFO/WARN/ERROR)
- ✅ Thread-safe operations for concurrent WiFi operations

---

# MODULE 1: DEAUTH/JAMMER TESTING SYSTEM

## Technical Requirements

### Network Scanner Engine
**Functionality:**
```
MUST implement continuous background scanning:
- Scan all 13 channels (2.4GHz) in rotating sequence
- Update interval: 3-5 seconds per complete cycle
- Store last 50 unique networks in circular buffer
- Track RSSI history for signal strength trending
```

**Data Structure to Display:**
```json
{
  "ssid": "NetworkName",
  "bssid": "AA:BB:CC:DD:EE:FF",
  "channel": 6,
  "rssi": -45,
  "encryption": "WPA2-PSK",
  "clients_count": 3,
  "beacon_rate": "10/sec",
  "last_seen": "timestamp"
}
```

### Traffic Monitor Implementation
**Requirements:**
- Implement promiscuous mode packet sniffer
- Parse and categorize frame types:
  - Beacon frames (0x80)
  - Probe requests (0x40)
  - Data frames (0x08)
  - Deauth frames (0xC0)
- Calculate real-time statistics:
  - Packets per second (PPS)
  - Data throughput estimation
  - Channel utilization percentage
- Store last 100 packets in ring buffer for display

**Visualization:**
- Real-time line chart showing PPS over last 60 seconds
- Bar chart for packet type distribution
- Live scrolling packet log with color coding

### Deauth Attack Engine
**Implementation Details:**
```cpp
// Deauth packet structure
uint8_t deauth_frame[26] = {
    0xC0, 0x00,  // Type/Subtype
    0x00, 0x00,  // Duration
    // Destination MAC (6 bytes)
    // Source MAC (6 bytes) 
    // BSSID (6 bytes)
    // Sequence number (2 bytes)
    0x07, 0x00   // Reason code
};
```

**Controls Required:**
- Target selection via dropdown (populated from scanner)
- Client selection:
  - Broadcast (FF:FF:FF:FF:FF:FF) for all clients
  - Individual client MAC selection
- Attack parameters:
  - Packets per second: 10-500 (slider)
  - Duration: Continuous or timed (1-300 seconds)
  - Channel lock: Auto or manual
- Attack metrics display:
  - Packets sent counter
  - Success rate estimation
  - Target status (online/offline detection)

### UI Layout Specification
```
┌─────────────────────────────────────────────────────────┐
│  [Network Scanner Panel - Left 30%]                     │
│  ┌──────────────────────────┐                          │
│  │ 📡 SSID | CH | RSSI | 👥  │                          │
│  │ Network1 | 6 | -45  | 3   │  [Traffic Monitor]      │
│  │ Network2 | 11| -67  | 1   │  [Real-time Charts]     │
│  └──────────────────────────┘                          │
│                                                         │
│  [Deauth Controls Panel - Right 30%]                   │
│  Target: [Dropdown▼]                                   │
│  Client: [All▼] Rate: [50 pkt/s]                       │
│  [🔴 START ATTACK] [⏹ STOP]                            │
│                                                         │
│  [Live Console Log - Bottom 20%]                       │
│  > [12:34:56] Sent 1000 deauth to AA:BB:CC...         │
└─────────────────────────────────────────────────────────┘
```

---

# MODULE 2: EVIL TWIN ACCESS POINT

## Dual-Mode Implementation

### Mode A: Custom Access Point
**User Interface:**
```html
<form id="customAP">
  SSID: <input type="text" maxlength="32" required>
  Password: <input type="password" minlength="8" maxlength="63">
  Channel: <select>[1-13]</select>
  Hidden SSID: <checkbox>
  Max Clients: <input type="number" min="1" max="8" value="4">
  <button>🚀 START CUSTOM AP</button>
</form>
```

**Backend Logic:**
```cpp
// Start AP with error handling
WiFi.softAP(ssid, password, channel, hidden, max_clients);
if(WiFi.softAPgetStationNum() == -1) {
    log_error("AP failed to start");
    return false;
}
// Setup DNS server for captive portal
dnsServer.start(53, "*", WiFi.softAPIP());
```

### Mode B: Network Cloning
**Step-by-Step Process:**
1. **Scan Phase:**
   - Display networks in signal strength order
   - Show visual signal bars
   - Highlight networks with encryption type badges

2. **Clone Configuration:**
   ```
   Selected: "Corporate WiFi" [-45 dBm]
   
   Clone Options:
   ☑ Exact SSID match
   ☐ Add suffix: [_]
   ☑ Match channel (6)
   ☐ Match encryption (WPA2)
   ☐ Open network (No password)
   
   [⚡ CLONE & START]
   ```

3. **Verification:**
   - Side-by-side comparison display
   - Original vs. Clone signal strength
   - Channel conflict detection warning

### Captive Portal System
**Template Engine:**
```javascript
const portalTemplates = {
  "generic": "wifi_login.html",
  "hotel": "hotel_portal.html", 
  "airport": "airport_wifi.html",
  "starbucks": "coffee_shop.html",
  "corporate": "enterprise_login.html"
};
```

**Credential Capture:**
- Intercept all HTTP requests via async web server
- Redirect to captive portal page
- POST credentials to `/submit_login`
- Store captured data:
```json
{
  "timestamp": "2026-01-07T12:34:56Z",
  "client_mac": "AA:BB:CC:DD:EE:FF",
  "username": "user@example.com",
  "password": "captured_password",
  "user_agent": "Mozilla/5.0..."
}
```

### Real-Time Dashboard
**Connected Clients Table:**
```
┌──────────────────┬─────────────┬─────────────┬──────────┬─────────┐
│ MAC Address      │ IP Address  │ Hostname    │ Duration │ Data    │
├──────────────────┼─────────────┼─────────────┼──────────┼─────────┤
│ AA:BB:CC:DD:EE:FF│ 192.168.4.2 │ iPhone-12   │ 00:05:23 │ 1.2 MB  │
│ 11:22:33:44:55:66│ 192.168.4.3 │ Samsung-S21 │ 00:02:15 │ 456 KB  │
└──────────────────┴─────────────┴─────────────┴──────────┴─────────┘

[Captured Credentials Panel]
📧 user1@email.com : ********** [👁 SHOW] [📋 COPY]
📧 user2@email.com : ********** [👁 SHOW] [📋 COPY]
```

---

# MODULE 3: MAN-IN-THE-MIDDLE ATTACK SUITE

## Three-Phase Architecture

### Phase 1: Network Selection Interface
**Requirements:**
```
Display scanning results with:
- Network name (SSID)
- Signal bars (visual indicator)
- Security type badge (🔒 WPA2 / 🔓 Open)
- Channel number
- Estimated distance (based on RSSI)

User Actions:
[Click to select] → [Show password field if encrypted] → [CONNECT button]
```

**Connection Status Feedback:**
```
Connecting to "Target Network"...
[▓▓▓▓░░░░░░] 40%
✅ Connected successfully!
IP: 192.168.1.150
Gateway: 192.168.1.1
```

### Phase 2: Network Reconnaissance Engine

**ARP Scanning Implementation:**
```cpp
// Implement ARP scan for entire subnet
for(int i=1; i<255; i++) {
    IPAddress target(192, 168, 1, i);
    sendARPRequest(target);
    delay(10); // Rate limiting
}
// Listen for ARP responses
parseARPResponses();
```

**Device Discovery Table:**
```
┌─────────────┬──────────────────┬────────────────┬──────────────┬────────┐
│ IP Address  │ MAC Address      │ Hostname       │ Manufacturer │ Type   │
├─────────────┼──────────────────┼────────────────┼──────────────┼────────┤
│ 192.168.1.1 │ AA:BB:CC:DD:EE:FF│ Router-Gateway │ TP-Link      │ 🌐     │
│ 192.168.1.10│ 11:22:33:44:55:66│ Johns-iPhone   │ Apple        │ 📱     │
│ 192.168.1.15│ 77:88:99:AA:BB:CC│ DESKTOP-XYZ    │ Dell         │ 💻     │
│ 192.168.1.20│ DD:EE:FF:11:22:33│ Smart-TV-LG    │ LG           │ 📺     │
└─────────────┴──────────────────┴────────────────┴──────────────┴────────┘

[Bulk Actions]
☐ Select All    🔍 Port Scan Selected    🎯 Set as MITM Target
```

**Advanced Device Profiling:**
- OS Detection via TTL analysis
- Open ports enumeration (common ports: 80, 443, 22, 23, 8080)
- Service detection (HTTP server identification)
- MAC vendor lookup from OUI database

### Phase 3: MITM Operations Control

**ARP Spoofing Engine:**
```cpp
// Send spoofed ARP replies
void performARPSpoofing(IPAddress victim, IPAddress gateway) {
    // Tell victim we are the gateway
    sendARPReply(victim, gateway_ip, our_mac);
    // Tell gateway we are the victim  
    sendARPReply(gateway, victim_ip, our_mac);
    // Repeat every 5 seconds
}
```

**Attack Control Panel:**
```
┌─────────────────────────────────────────────┐
│ MITM ATTACK STATUS                          │
│ Target: 192.168.1.10 (Johns-iPhone)        │
│ Gateway: 192.168.1.1                       │
│ Status: 🟢 ACTIVE (00:05:32)               │
│                                             │
│ Traffic Statistics:                         │
│ ↓ Received: 1,523 packets (2.4 MB)        │
│ ↑ Forwarded: 1,520 packets (2.4 MB)       │
│ ✂️ Intercepted: 3 packets                  │
│                                             │
│ [⏸ PAUSE] [⏹ STOP] [📊 VIEW PACKETS]     │
└─────────────────────────────────────────────┘
```

### Packet Injection System

**UI Design:**
```html
<div id="injectionPanel">
  <h3>🎯 PACKET INJECTION CONTROL</h3>
  
  <label>Protocol:</label>
  <select id="protocol">
    <option>TCP</option>
    <option>UDP</option>
    <option>HTTP</option>
    <option>HTTPS (best effort)</option>
  </select>
  
  <label>Target Port:</label>
  <input type="number" id="port" value="80">
  
  <label>Payload Type:</label>
  <select id="payloadType">
    <option>Raw Hex</option>
    <option>ASCII Text</option>
    <option>JavaScript Code</option>
    <option>HTML Injection</option>
  </select>
  
  <label>Payload Content:</label>
  <textarea id="payload" rows="10"></textarea>
  
  <label>Injection Trigger:</label>
  <select id="trigger">
    <option>Manual (Button)</option>
    <option>On HTTP GET Request</option>
    <option>On HTTP POST Request</option>
    <option>On DNS Query</option>
    <option>Continuous (every N packets)</option>
  </select>
  
  <button id="injectBtn">💉 INJECT PAYLOAD</button>
</div>
```

**Payload Template Library:**
```javascript
const payloadTemplates = {
  "js_alert": "<script>alert('Injected!');</script>",
  "js_redirect": "<script>window.location='http://attacker.com';</script>",
  "dns_spoof": "DNS response modification for domain.com",
  "http_iframe": "<iframe src='http://phishing.com' style='display:none'></iframe>",
  "credential_stealer": "<!-- Form hijacking script -->",
  "ssl_strip": "<!-- HTTPS to HTTP downgrade -->"
};
```

### Traffic Monitor & Analysis
```
┌─────────────────────────────────────────────────────────┐
│ 🔍 INTERCEPTED TRAFFIC                                  │
├─────────────────────────────────────────────────────────┤
│ Filters: [All ▼] [HTTP] [HTTPS] [DNS] [Other]         │
├──────────┬────────────┬─────────────┬──────────────────┤
│ Time     │ Protocol   │ Source→Dest │ Info             │
├──────────┼────────────┼─────────────┼──────────────────┤
│ 12:34:01 │ HTTP       │ .10→.1      │ GET /index.html  │
│ 12:34:02 │ DNS        │ .10→8.8.8.8 │ Query google.com │
│ 12:34:03 │ HTTPS      │ .10→1.1.1.1 │ TLS Handshake    │
└──────────┴────────────┴─────────────┴──────────────────┘

[📥 DOWNLOAD PCAP] [🔄 REFRESH] [🗑 CLEAR LOG]
```

**Captured Data Viewer:**
```
[HTTP Request Details]
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
URL: http://example.com/login.php
Method: POST
Headers:
  Host: example.com
  Cookie: session_id=abc123
  User-Agent: Mozilla/5.0...
  
POST Data:
  username=john.doe
  password=secretpass123
  
[📋 COPY] [💉 INJECT MODIFIED] [⛔ DROP PACKET]
```

---

# MODULE 4: SPY CAMERA SYSTEM

## Access Point Configuration

**UI Form:**
```html
<div id="cameraConfig">
  <h2>📷 SPY CAMERA SETUP</h2>
  
  <label>Access Point SSID:</label>
  <input type="text" id="camSSID" placeholder="Enter custom SSID" maxlength="32">
  
  <label>Access Point Password:</label>
  <input type="password" id="camPass" placeholder="Min 8 characters" minlength="8">
  
  <label>Hidden Network:</label>
  <input type="checkbox" id="hiddenAP"> Enable
  
  <button id="startCamAP">🚀 START CAMERA AP</button>
</div>

<div id="connectionInfo" style="display:none;">
  <h3>✅ Camera AP Active</h3>
  <p>📡 SSID: <strong id="activSSID"></strong></p>
  <p>🔑 Password: <strong id="activePass"></strong></p>
  <p>🌐 Stream URL: <strong id="streamURL"></strong></p>
  <div id="qrCode"></div>
  <p>👥 Connected Clients: <span id="clientCount">0</span></p>
</div>
```

## Camera Streaming Implementation

**Camera Initialization:**
```cpp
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
config.frame_size = FRAMESIZE_VGA; // Adjustable
config.jpeg_quality = 12; // Lower = better quality
config.fb_count = 2; // Double buffering

esp_camera_init(&config);
```

**Streaming Server:**
```cpp
// MJPEG stream handler
server.on("/stream", HTTP_GET, [](AsyncWebServerRequest *request){
    AsyncWebServerResponse *response = request->beginResponse(
        "multipart/x-mixed-replace; boundary=frame"
    );
    // Stream frames continuously
});
```

## Camera Control Dashboard

**Live View Interface:**
```
┌─────────────────────────────────────────────────────────┐
│  [LIVE CAMERA FEED - Center 70%]                       │
│  ┌───────────────────────────────────────────────────┐ │
│  │                                                   │ │
│  │           [Live MJPEG Stream Display]            │ │
│  │                                                   │ │
│  │                                                   │ │
│  └───────────────────────────────────────────────────┘ │
│                                                         │
│  [Camera Controls - Bottom Panel]                      │
│  Resolution: [QQVGA▼] [QVGA] [VGA] [SVGA] [XGA]       │
│  Quality: [▓▓▓▓▓▓░░░░] 12                             │
│  Brightness: [▓▓▓▓▓▓▓▓░░] +2                          │
│  Contrast: [▓▓▓▓▓░░░░░░] 0                            │
│                                                         │
│  [⬆️ Flip V] [⬅️ Flip H] [📸 Snapshot] [⏺ Record]     │
└─────────────────────────────────────────────────────────┘
```

**Advanced Features:**
```html
<div id="advancedCameraControls">
  <h4>Advanced Settings</h4>
  
  <label>Frame Rate:</label>
  <select id="fps">
    <option>5 FPS</option>
    <option selected>15 FPS</option>
    <option>25 FPS</option>
  </select>
  
  <label>Motion Detection:</label>
  <input type="checkbox" id="motionDetect"> Enable
  <input type="range" id="motionSensitivity" min="0" max="100" value="50">
  <span>Sensitivity: <span id="sensValue">50</span>%</span>
  
  <label>Night Mode:</label>
  <input type="checkbox" id="nightMode"> Auto Adjust Exposure
  
  <label>Timestamp Overlay:</label>
  <input type="checkbox" id="timestamp" checked> Show Date/Time
  
  <button id="captureSnapshot">📸 Take Photo</button>
  <button id="startRecording">⏺ Start Recording</button>
</div>

<div id="motionEvents" style="display:none;">
  <h4>🚨 Motion Detection Log</h4>
  <ul id="motionList">
    <li>[12:34:56] Motion detected - Snapshot saved</li>
    <li>[12:35:12] Motion detected - Snapshot saved</li>
  </ul>
</div>
```

---

# WEB INTERFACE DESIGN SPECIFICATIONS

## Cyberpunk/Hacker Theme - Detailed Design System

### Color Palette
```css
:root {
  /* Primary Colors */
  --bg-primary: #0a0e27;
  --bg-secondary: #1a1f3a;
  --bg-tertiary: #2a2f4a;
  
  /* Accent Colors */
  --neon-green: #00ff41;
  --neon-cyan: #00d9ff;
  --neon-pink: #ff006e;
  --neon-purple: #b300ff;
  
  /* Text Colors */
  --text-primary: #e0e0e0;
  --text-secondary: #a0a0a0;
  --text-accent: var(--neon-green);
  
  /* Status Colors */
  --success: #00ff41;
  --warning: #ffaa00;
  --error: #ff0040;
  --info: #00d9ff;
}
```

### Typography
```css
/* Import cyberpunk fonts */
@import url('https://fonts.googleapis.com/css2?family=Share+Tech+Mono&family=Orbitron:wght@400;700;900&display=swap');

body {
  font-family: 'Share Tech Mono', monospace;
  background: var(--bg-primary);
  color: var(--text-primary);
}

h1, h2, h3 {
  font-family: 'Orbitron', sans-serif;
  text-transform: uppercase;
  letter-spacing: 2px;
  text-shadow: 0 0 10px var(--neon-green);
}
```

### Animated Background
```css
/* Matrix-style digital rain effect */
#matrix-bg {
  position: fixed;
  top: 0;
  left: 0;
  width: 100%;
  height: 100%;
  z-index: -1;
  opacity: 0.1;
}

/* OR Cyberpunk grid */
.cyber-console .log-entry {
  margin: 2px 0;
  padding: 2px 5px;
  border-left: 2px solid transparent;
  transition: all 0.2s;
}

.cyber-console .log-entry.error {
  color: var(--error);
  border-left-color: var(--error);
}

.cyber-console .log-entry.warning {
  color: var(--warning);
  border-left-color: var(--warning);
}

.cyber-console .log-entry.success {
  color: var(--success);
  border-left-color: var(--success);
}

/* Scrollbar styling */
.cyber-console::-webkit-scrollbar {
  width: 8px;
}

.cyber-console::-webkit-scrollbar-track {
  background: #000;
}

.cyber-console::-webkit-scrollbar-thumb {
  background: var(--neon-green);
  box-shadow: 0 0 10px var(--neon-green);
}
```

### Navigation Menu
```css
.cyber-nav {
  display: flex;
  justify-content: space-around;
  background: rgba(26, 31, 58, 0.95);
  border-bottom: 2px solid var(--neon-cyan);
  padding: 0;
  margin: 0;
  list-style: none;
}

.cyber-nav-item {
  flex: 1;
  text-align: center;
  position: relative;
}

.cyber-nav-item a {
  display: block;
  padding: 20px;
  color: var(--text-primary);
  text-decoration: none;
  text-transform: uppercase;
  font-weight: bold;
  transition: all 0.3s;
  position: relative;
}

.cyber-nav-item a:before {
  content: '';
  position: absolute;
  bottom: 0;
  left: 0;
  width: 0;
  height: 2px;
  background: linear-gradient(90deg, var(--neon-green), var(--neon-cyan));
  transition: width 0.3s;
}

.cyber-nav-item a:hover:before,
.cyber-nav-item.active a:before {
  width: 100%;
}

.cyber-nav-item a:hover {
  background: rgba(0, 255, 65, 0.1);
  text-shadow: 0 0 10px var(--neon-green);
}
```

---

# LAYOUT STRUCTURE

## Main Application Layout
```html
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>ESP32 PENTEST SUITE</title>
    <link rel="stylesheet" href="styles.css">
</head>
<body>
    <!-- Animated Background -->
    <canvas id="matrix-bg"></canvas>
    
    <!-- Header -->
    <header class="cyber-header">
        <h1 class="glitch-text" data-text="ESP32 PENETRATION TESTING SUITE">
            ESP32 PENETRATION TESTING SUITE
        </h1>
        <div class="status-bar">
            <span>📡 ESP32 Status: <span id="esp-status">ONLINE</span></span>
            <span>🔋 Heap: <span id="heap-free">0</span> KB</span>
            <span>⏱ Uptime: <span id="uptime">00:00:00</span></span>
        </div>
    </header>
    
    <!-- Navigation -->
    <nav>
        <ul class="cyber-nav">
            <li class="cyber-nav-item active"><a href="#deauth">DEAUTH</a></li>
            <li class="cyber-nav-item"><a href="#eviltwin">EVIL TWIN</a></li>
            <li class="cyber-nav-item"><a href="#mitm">MITM</a></li>
            <li class="cyber-nav-item"><a href="#camera">SPY CAM</a></li>
            <li class="cyber-nav-item"><a href="#settings">SETTINGS</a></li>
        </ul>
    </nav>
    
    <!-- Main Content Area -->
    <main id="app-container">
        <!-- Modules loaded dynamically here -->
    </main>
    
    <!-- Console (Always Visible) -->
    <footer>
        <div class="cyber-console" id="console">
            <div class="log-entry success">[SYSTEM] ESP32 Pentest Suite v1.0 Initialized</div>
        </div>
    </footer>
    
    <script src="app.js"></script>
</body>
</html>
```

## Responsive Design
```css
/* Mobile First Approach */
@media (max-width: 768px) {
  .cyber-nav {
    flex-direction: column;
  }
  
  .cyber-panel {
    margin: 10px;
  }
  
  /* Stack panels vertically on mobile */
  .grid-3-col {
    grid-template-columns: 1fr !important;
  }
  
  /* Increase touch targets */
  .cyber-button {
    padding: 15px 30px;
    font-size: 16px;
  }
}

/* Tablet */
@media (min-width: 769px) and (max-width: 1024px) {
  .grid-3-col {
    grid-template-columns: repeat(2, 1fr);
  }
}

/* Desktop */
@media (min-width: 1025px) {
  .grid-3-col {
    grid-template-columns: repeat(3, 1fr);
  }
}
```

---

# WEBSOCKET REAL-TIME COMMUNICATION

## Implementation Requirements

### Backend WebSocket Server
```cpp
#include <ESPAsyncWebServer.h>
AsyncWebSocket ws("/ws");

void onWsEvent(AsyncWebSocket *server, AsyncWebSocketClient *client, 
               AwsEventType type, void *arg, uint8_t *data, size_t len) {
    if(type == WS_EVT_CONNECT) {
        Serial.println("WebSocket client connected");
        client->text("{\"type\":\"status\",\"data\":\"connected\"}");
    }
    else if(type == WS_EVT_DISCONNECT) {
        Serial.println("WebSocket client disconnected");
    }
    else if(type == WS_EVT_DATA) {
        // Parse incoming JSON commands
        StaticJsonDocument<200> doc;
        deserializeJson(doc, data);
        
        String cmd = doc["command"];
        handleCommand(cmd, doc["params"], client);
    }
}

void setup() {
    ws.onEvent(onWsEvent);
    server.addHandler(&ws);
}

// Send updates to all connected clients
void broadcastUpdate(String type, JsonObject data) {
    StaticJsonDocument<1024> doc;
    doc["type"] = type;
    doc["data"] = data;
    
    String json;
    serializeJson(doc, json);
    ws.textAll(json);
}
```

### Frontend WebSocket Client
```javascript
class ESP32Connection {
    constructor() {
        this.ws = null;
        this.reconnectAttempts = 0;
        this.maxReconnectAttempts = 5;
        this.connect();
    }
    
    connect() {
        const wsURL = `ws://${window.location.hostname}/ws`;
        this.ws = new WebSocket(wsURL);
        
        this.ws.onopen = () => {
            console.log('✅ Connected to ESP32');
            this.reconnectAttempts = 0;
            this.updateStatus('ONLINE');
            logToConsole('success', 'Connected to ESP32');
        };
        
        this.ws.onmessage = (event) => {
            const msg = JSON.parse(event.data);
            this.handleMessage(msg);
        };
        
        this.ws.onerror = (error) => {
            console.error('WebSocket error:', error);
            logToConsole('error', 'Connection error');
        };
        
        this.ws.onclose = () => {
            console.log('Disconnected from ESP32');
            this.updateStatus('OFFLINE');
            this.reconnect();
        };
    }
    
    reconnect() {
        if(this.reconnectAttempts < this.maxReconnectAttempts) {
            this.reconnectAttempts++;
            console.log(`Reconnecting... Attempt ${this.reconnectAttempts}`);
            setTimeout(() => this.connect(), 3000);
        } else {
            logToConsole('error', 'Failed to reconnect. Please refresh the page.');
        }
    }
    
    send(command, params = {}) {
        if(this.ws.readyState === WebSocket.OPEN) {
            const msg = JSON.stringify({ command, params });
            this.ws.send(msg);
        } else {
            logToConsole('error', 'Not connected to ESP32');
        }
    }
    
    handleMessage(msg) {
        switch(msg.type) {
            case 'scan_result':
                updateNetworkList(msg.data);
                break;
            case 'client_connected':
                addClientToTable(msg.data);
                break;
            case 'deauth_stats':
                updateDeauthStats(msg.data);
                break;
            case 'traffic_data':
                updateTrafficGraph(msg.data);
                break;
            case 'log':
                logToConsole(msg.level, msg.message);
                break;
            case 'heap_status':
                document.getElementById('heap-free').textContent = msg.data.free;
                break;
            default:
                console.log('Unknown message type:', msg.type);
        }
    }
    
    updateStatus(status) {
        const statusEl = document.getElementById('esp-status');
        statusEl.textContent = status;
        statusEl.className = status === 'ONLINE' ? 'status-online' : 'status-offline';
    }
}

// Initialize connection
const esp32 = new ESP32Connection();
```

---

# AUTHENTICATION SYSTEM

## Login Page
```html
<div id="loginScreen" class="cyber-panel login-panel">
    <h2>🔐 SYSTEM ACCESS</h2>
    <form id="loginForm">
        <div class="form-group">
            <label>USERNAME</label>
            <input type="text" id="username" class="cyber-input" required>
        </div>
        <div class="form-group">
            <label>PASSWORD</label>
            <input type="password" id="password" class="cyber-input" required>
        </div>
        <button type="submit" class="cyber-button">ACCESS SYSTEM</button>
    </form>
    <div class="warning-box">
        ⚠️ UNAUTHORIZED ACCESS IS PROHIBITED
        <br>This tool is for authorized security testing only.
        <br>All activities are logged.
    </div>
</div>
```

## Session Management
```cpp
// Backend session handling
#include <map>
#include <random>

struct Session {
    String token;
    unsigned long createdAt;
    unsigned long lastActivity;
    bool isValid;
};

std::map<String, Session> activeSessions;

String generateToken() {
    const char charset[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
    String token = "";
    for(int i = 0; i < 32; i++) {
        token += charset[random(0, sizeof(charset)-1)];
    }
    return token;
}

bool authenticateUser(String username, String password) {
    // Check against stored credentials
    // Default: admin / admin123 (force change on first login)
    if(username == "admin" && password == "admin123") {
        return true;
    }
    return false;
}

String createSession(String username) {
    String token = generateToken();
    Session session;
    session.token = token;
    session.createdAt = millis();
    session.lastActivity = millis();
    session.isValid = true;
    activeSessions[token] = session;
    return token;
}

bool validateSession(String token) {
    if(activeSessions.find(token) != activeSessions.end()) {
        Session &session = activeSessions[token];
        // Check if session expired (1 hour timeout)
        if(millis() - session.lastActivity > 3600000) {
            session.isValid = false;
            return false;
        }
        session.lastActivity = millis();
        return session.isValid;
    }
    return false;
}
```

---

# CONFIGURATION SYSTEM

## Settings Page
```html
<div id="settingsModule" class="module-container">
    <div class="cyber-panel">
        <h2>⚙️ SYSTEM CONFIGURATION</h2>
        
        <section>
            <h3>Device Settings</h3>
            <label>Device Hostname:</label>
            <input type="text" id="hostname" class="cyber-input" value="ESP32-Pentest">
            
            <label>WiFi Power:</label>
            <select id="wifiPower" class="cyber-select">
                <option value="20">20 dBm (Max)</option>
                <option value="18">18 dBm (High)</option>
                <option value="15" selected>15 dBm (Medium)</option>
                <option value="10">10 dBm (Low)</option>
            </select>
            
            <label>LED Indicator:</label>
            <input type="checkbox" id="ledEnabled" checked> Enable Status LED
        </section>
        
        <section>
            <h3>Security Settings</h3>
            <label>Admin Username:</label>
            <input type="text" id="adminUser" class="cyber-input" value="admin">
            
            <label>New Password:</label>
            <input type="password" id="newPassword" class="cyber-input" placeholder="Leave blank to keep current">
            
            <label>Confirm Password:</label>
            <input type="password" id="confirmPassword" class="cyber-input">
            
            <button class="cyber-button" onclick="changePassword()">
                UPDATE CREDENTIALS
            </button>
        </section>
        
        <section>
            <h3>Auto-Start Configuration</h3>
            <label>Boot Mode:</label>
            <select id="bootMode" class="cyber-select">
                <option value="idle">Idle (Default)</option>
                <option value="deauth">Deauth Scanner</option>
                <option value="eviltwin">Evil Twin AP</option>
                <option value="camera">Spy Camera</option>
            </select>
            
            <div id="bootConfig" style="display:none;">
                <!-- Dynamic configuration based on selected boot mode -->
            </div>
        </section>
        
        <section>
            <h3>Logging Configuration</h3>
            <label>Log Level:</label>
            <select id="logLevel" class="cyber-select">
                <option value="debug">DEBUG (Verbose)</option>
                <option value="info" selected>INFO (Normal)</option>
                <option value="warn">WARNING</option>
                <option value="error">ERROR Only</option>
            </select>
            
            <label>Log Storage:</label>
            <input type="checkbox" id="saveToSD"> Save logs to SD Card
            
            <button class="cyber-button" onclick="downloadLogs()">
                📥 DOWNLOAD LOGS
            </button>
            <button class="cyber-button warning" onclick="clearLogs()">
                🗑️ CLEAR LOGS
            </button>
        </section>
        
        <section>
            <h3>System Actions</h3>
            <button class="cyber-button" onclick="saveSettings()">
                💾 SAVE SETTINGS
            </button>
            <button class="cyber-button" onclick="rebootDevice()">
                🔄 REBOOT DEVICE
            </button>
            <button class="cyber-button error" onclick="factoryReset()">
                ⚠️ FACTORY RESET
            </button>
        </section>
        
        <section>
            <h3>Firmware Information</h3>
            <div class="info-grid">
                <div>Version: <strong id="fwVersion">1.0.0</strong></div>
                <div>Build Date: <strong id="buildDate">2026-01-07</strong></div>
                <div>Chip ID: <strong id="chipID">0x1234567890</strong></div>
                <div>Flash Size: <strong id="flashSize">4 MB</strong></div>
            </div>
            
            <button class="cyber-button" onclick="checkUpdate()">
                🔍 CHECK FOR UPDATES
            </button>
        </section>
    </div>
</div>
```

---

# ERROR HANDLING & RECOVERY

## Global Error Handler
```cpp
// Watchdog timer setup
#include "esp_task_wdt.h"

void setup() {
    // Configure watchdog (10 second timeout)
    esp_task_wdt_init(10, true);
    esp_task_wdt_add(NULL);
    
    // Set up error handlers
    esp_register_shutdown_handler(&onShutdown);
}

void loop() {
    // Reset watchdog
    esp_task_wdt_reset();
    
    // Your code here
}

// Graceful shutdown
void onShutdown() {
    Serial.println("System shutting down...");
    // Stop all attacks
    stopDeauth();
    stopMITM();
    WiFi.disconnect();
    WiFi.softAPdisconnect();
    // Save critical data
    saveConfigToSPIFFS();
}

// Memory monitoring
void checkMemory() {
    size_t freeHeap = ESP.getFreeHeap();
    if(freeHeap < 20000) { // Less than 20KB free
        Serial.println("⚠️ LOW MEMORY WARNING");
        // Attempt recovery
        cleanupOldData();
        if(ESP.getFreeHeap() < 10000) {
            // Critical - restart
            ESP.restart();
        }
    }
}
```

## Frontend Error Handling
```javascript
// Global error handler
window.onerror = function(msg, url, lineNo, columnNo, error) {
    logToConsole('error', `JavaScript Error: ${msg}`);
    console.error('Error details:', {msg, url, lineNo, columnNo, error});
    return false;
};

// API call wrapper with error handling
async function apiCall(endpoint, data = {}) {
    try {
        const response = await fetch(endpoint, {
            method: 'POST',
            headers: {
                'Content-Type': 'application/json',
                'Authorization': `Bearer ${getSessionToken()}`
            },
            body: JSON.stringify(data)
        });
        
        if(!response.ok) {
            throw new Error(`HTTP ${response.status}: ${response.statusText}`);
        }
        
        return await response.json();
    } catch(error) {
        logToConsole('error', `API call failed: ${error.message}`);
        showNotification('error', 'Operation failed. Check console for details.');
        return null;
    }
}

// User notifications
function showNotification(type, message, duration = 5000) {
    const notification = document.createElement('div');
    notification.className = `notification notification-${type}`;
    notification.textContent = message;
    
    document.body.appendChild(notification);
    
    setTimeout(() => {
        notification.classList.add('fade-out');
        setTimeout(() => notification.remove(), 300);
    }, duration);
}
```

---

# PERFORMANCE OPTIMIZATION

## Memory Management
```cpp
// Use PROGMEM for constant strings
const char HTML_TEMPLATE[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
...
</html>
)rawliteral";

// Efficient string handling
void sendLargeHTML(AsyncWebServerRequest *request) {
    AsyncWebServerResponse *response = request->beginResponse_P(200, "text/html", HTML_TEMPLATE);
    request->send(response);
}

// Clean up camera buffer
void releaseCamera() {
    camera_fb_t *fb = esp_camera_fb_get();
    if(fb) {
        esp_camera_fb_return(fb);
    }
}
```

## Async Operations
```cpp
// Non-blocking network scan
void asyncNetworkScan() {
    static unsigned long lastScan = 0;
    if(millis() - lastScan > 5000) { // Scan every 5 seconds
        WiFi.scanNetworks(true); // Async scan
        lastScan = millis();
    }
    
    int n = WiFi.scanComplete();
    if(n >= 0) {
        // Process results
        StaticJsonDocument<2048> doc;
        JsonArray networks = doc.createNestedArray("networks");
        
        for(int i = 0; i < n; i++) {
            JsonObject net = networks.createNestedObject();
            net["ssid"] = WiFi.SSID(i);
            net["rssi"] = WiFi.RSSI(i);
            net["channel"] = WiFi.channel(i);
            net["encryption"] = getEncryptionType(WiFi.encryptionType(i));
        }
        
        // Send via WebSocket
        String json;
        serializeJson(doc, json);
        ws.textAll(json);
        
        WiFi.scanDelete();
    }
}
```

---

# TESTING & VALIDATION

## Unit Test Checklist
```cpp
// Include test cases for each module

void testNetworkScanning() {
    Serial.println("Testing network scanning...");
    WiFi.scanNetworks();
    assert(WiFi.scanComplete() >= 0);
    Serial.println("✓ Network scanning works");
}

void testAPCreation() {
    Serial.println("Testing AP creation...");
    WiFi.softAP("TestAP", "12345678");
    assert(WiFi.softAPIP().toString() != "0.0.0.0");
    Serial.println("✓ AP creation works");
}

void testCameraInit() {
    Serial.println("Testing camera initialization...");
    camera_config_t config;
    // ... configure
    esp_err_t err = esp_camera_init(&config);
    assert(err == ESP_OK);
    Serial.println("✓ Camera initialization works");
}

void runAllTests() {
    Serial.println("\n=== Running System Tests ===");
    testNetworkScanning();
    testAPCreation();
    testCameraInit();
    Serial.println("=== All Tests Passed ===\n");
}
```

---

# DELIVERABLES SPECIFICATION

## Required Files Structure
```
ESP32-Pentest-Suite/
├── src/
│   ├── main.ino                 # Main Arduino sketch
│   ├── config.h                 # Configuration constants
│   ├── network.cpp/h            # Network operations
│   ├── deauth.cpp/h             # Deauth module
│   ├── eviltwin.cpp/h           # Evil Twin module
│   ├── mitm.cpp/h               # MITM module
│   ├── camera.cpp/h             # Camera module
│   ├── webserver.cpp/h          # Web server handlers
│   └── utils.cpp/h              # Utility functions
├── data/                        # SPIFFS/LittleFS files
│   ├── index.html
│   ├── styles.css
│   ├── app.js
│   ├── modules/
│   │   ├── deauth.js
│   │   ├── eviltwin.js
│   │   ├── mitm.js
│   │   └── camera.js
│   └── assets/
│       ├── icons/
│       └── fonts/
├── libraries/                    # Required libraries
│   └── dependencies.txt
├── docs/
│   ├── INSTALLATION.md
│   ├── USAGE.md
│   ├── API_REFERENCE.md
│   └── LEGAL_DISCLAIMER.md
├── README.md
└── LICENSE
```

## Code Quality Requirements
- ✅ All functions must have descriptive comments
- ✅ Variable names must be meaningful (no single letters except loop counters)
- ✅ Error handling for ALL operations
- ✅ Memory leak prevention (free all allocations)
- ✅ Consistent code style (use clang-format)
- ✅ No hardcoded values (use constants/config)
- ✅ Modular design (each module independent)

## Documentation Requirements
1. **Installation Guide** must include:
   - Arduino IDE setup
   - Library installation commands
   - Board manager URLs
   - Upload instructions
   - Troubleshooting section

2. **Usage Guide** must include:
   - Feature overview with screenshots
   - Step-by-step tutorials for each module
   - Best practices
   - Safety guidelines

3. **API Reference** must document:
   - All WebSocket commands with examples
   - REST endpoints
   - Response formats
   - Error codes

---

# LEGAL & ETHICAL CONSIDERATIONS

## Disclaimer (MUST BE PROMINENTLY DISPLAYED)
```html
<div class="legal-disclaimer">
    <h2>⚠️ LEGAL DISCLAIMER ⚠️</h2>
    <p><strong>AUTHORIZED USE ONLY</strong></p>
    <ul>
        <li>This tool is designed for authorized penetration testing and security research ONLY</li>
        <li>Unauthorized access to computer networks is illegal under computer fraud laws</li>
        <li>Using this tool against networks you don't own or have explicit permission to test is a CRIME</li>
        <li>WiFi jamming violates telecommunications regulations in most countries</li>
        <li>Users are solely responsible for ensuring their use complies with applicable laws</li>
        <li>The developer assumes NO LIABILITY for misuse of this tool</li>
        <li>All activities performed with this tool are logged</li>
    </ul>
    <label>
        <input type="checkbox" id="acceptDisclaimer" required>
        I understand and accept these terms. I will only use this tool for authorized testing.
    </label>
</div>
```

---

# FINAL PROMPT SUMMARY

## What You Need to Build:
A complete, professional-grade ESP32-CAM penetration testing suite with:

1. **Four fully functional modules**: Deauth/Scanner, Evil Twin, MITM, Spy Camera
2. **Cyberpunk-themed web interface**: Dark theme, neon accents, glitch effects, animations
3. **Real-time communication**: WebSocket-based updates, no page refreshes
4. **Security features**: Authentication, session management, access logging
5. **Mobile-responsive**: Works on all devices
6. **Robust error handling**: Watchdog timer, memory management, graceful failures
7. **Professional code quality**: Well-commented, modular, maintainable
8. **Complete documentation**: Installation, usage, API reference

## Key Technologies:
- ESP32 Arduino Core
- ESPAsyncWebServer + AsyncTCP
- WebSocket for real-time updates
- SPIFFS/LittleFS for web files
- ArduinoJson for data exchange
- Chart.js for visualizations

## Success Criteria:
- All modules work independently and can be switched between seamlessly
- Web interface loads in <2 seconds
- Real-time updates with <500ms latency
- No memory leaks during extended operation (8+ hours)
- Handles multiple simultaneous clients
- Recovery from errors without requiring restart
- Professional, polished user experience

## Development Priority:
1. Core functionality (make it work)
2. Web interface (make it usable)
3. Real-time features (make it responsive)
4. Polish & optimization (make it professional)

**Build this as a production-ready tool that could be sold commercially. Quality over speed - take the time to do it right.**-grid {
  background-image: 
    linear-gradient(var(--neon-cyan) 1px, transparent 1px),
    linear-gradient(90deg, var(--neon-cyan) 1px, transparent 1px);
  background-size: 50px 50px;
  opacity: 0.1;
}
```

### Button Styles
```css
.cyber-button {
  background: linear-gradient(45deg, var(--neon-green), var(--neon-cyan));
  border: 2px solid var(--neon-green);
  color: var(--bg-primary);
  padding: 12px 24px;
  text-transform: uppercase;
  font-weight: bold;
  cursor: pointer;
  position: relative;
  overflow: hidden;
  transition: all 0.3s ease;
  clip-path: polygon(5% 0%, 100% 0%, 95% 100%, 0% 100%);
}

.cyber-button:hover {
  box-shadow: 0 0 20px var(--neon-green);
  transform: translateY(-2px);
}

.cyber-button:before {
  content: '';
  position: absolute;
  top: 0;
  left: -100%;
  width: 100%;
  height: 100%;
  background: linear-gradient(90deg, transparent, rgba(255,255,255,0.3), transparent);
  transition: left 0.5s;
}

.cyber-button:hover:before {
  left: 100%;
}
```

### Panel/Card Styles
```css
.cyber-panel {
  background: rgba(26, 31, 58, 0.9);
  border: 1px solid var(--neon-cyan);
  border-radius: 0;
  padding: 20px;
  position: relative;
  box-shadow: 
    inset 0 0 20px rgba(0, 217, 255, 0.1),
    0 0 20px rgba(0, 217, 255, 0.2);
}

.cyber-panel:before {
  content: '';
  position: absolute;
  top: -2px;
  left: -2px;
  right: -2px;
  bottom: -2px;
  background: linear-gradient(45deg, var(--neon-green), var(--neon-cyan), var(--neon-pink), var(--neon-purple));
  z-index: -1;
  border-radius: inherit;
  opacity: 0;
  transition: opacity 0.3s;
}

.cyber-panel:hover:before {
  opacity: 1;
}
```

### Glitch Effect
```css
@keyframes glitch {
  0% {
    transform: translate(0);
  }
  20% {
    transform: translate(-2px, 2px);
  }
  40% {
    transform: translate(-2px, -2px);
  }
  60% {
    transform: translate(2px, 2px);
  }
  80% {
    transform: translate(2px, -2px);
  }
  100% {
    transform: translate(0);
  }
}

.glitch {
  animation: glitch 0.3s infinite;
}

.glitch-text {
  position: relative;
}

.glitch-text:before,
.glitch-text:after {
  content: attr(data-text);
  position: absolute;
  top: 0;
  left: 0;
  width: 100%;
  height: 100%;
}

.glitch-text:before {
  left: 2px;
  text-shadow: -2px 0 var(--neon-pink);
  clip: rect(24px, 550px, 90px, 0);
  animation: glitch-anim-2 3s infinite linear alternate-reverse;
}

.glitch-text:after {
  left: -2px;
  text-shadow: -2px 0 var(--neon-cyan);
  clip: rect(85px, 550px, 140px, 0);
  animation: glitch-anim 2.5s infinite linear alternate-reverse;
}
```

### Loading Spinner
```css
.cyber-loader {
  border: 3px solid var(--bg-secondary);
  border-top: 3px solid var(--neon-green);
  border-radius: 50%;
  width: 40px;
  height: 40px;
  animation: spin 1s linear infinite;
  box-shadow: 0 0 20px var(--neon-green);
}

@keyframes spin {
  0% { transform: rotate(0deg); }
  100% { transform: rotate(360deg); }
}
```

### Data Tables
```css
.cyber-table {
  width: 100%;
  border-collapse: collapse;
  background: rgba(26, 31, 58, 0.5);
}

.cyber-table thead {
  background: linear-gradient(90deg, var(--neon-green), var(--neon-cyan));
  color: var(--bg-primary);
}

.cyber-table th {
  padding: 15px;
  text-align: left;
  text-transform: uppercase;
  font-weight: bold;
}

.cyber-table td {
  padding: 12px 15px;
  border-bottom: 1px solid rgba(0, 217, 255, 0.2);
}

.cyber-table tr:hover {
  background: rgba(0, 255, 65, 0.1);
  box-shadow: inset 0 0 10px rgba(0, 255, 65, 0.3);
}
```

### Console/Terminal Style
```css
.cyber-console {
  background: #000;
  border: 2px solid var(--neon-green);
  padding: 15px;
  height: 300px;
  overflow-y: auto;
  font-family: 'Courier New', monospace;
  color: var(--neon-green);
  box-shadow: 
    inset 0 0 30px rgba(0, 255, 65, 0.2),
    0 0 20px rgba(0, 255, 65, 0.3);
}

.cyber