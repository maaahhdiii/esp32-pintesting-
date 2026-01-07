# ESP32-CAM Penetration Testing Suite v1.0

**LEGAL NOTICE**: This firmware is for **AUTHORIZED SECURITY TESTING ONLY** on networks you own or have explicit written permission to test. Unauthorized use is illegal under computer fraud and wiretapping laws.

---

## 📋 Overview

A modular ESP32-CAM-based penetration testing suite featuring:
- **Network Scanner**: Detect WiFi networks with detailed info
- **Live Camera Stream**: MJPEG streaming at `/stream`
- **WebSocket Control Panel**: Real-time command/status interface
- **Attack Modules** (disabled by default):
  - Deauthentication frame injection
  - Evil Twin AP
  - DNS spoofing

**Safety**: Attack functionality is **disabled by default** via `DISABLE_ATTACKS=1` compile-time guard.

---

## 🔧 Hardware Requirements

- **Board**: AI-Thinker ESP32-CAM
- **Programmer**: FTDI or USB-to-TTL adapter (3.3V)
- **Connections**:
  - GPIO 0 → GND (programming mode)
  - 5V, GND, TX, RX connected

---

## 🚀 Quick Start (PlatformIO - Recommended)

### 1. Install PlatformIO
```bash
# Via VS Code: Install PlatformIO IDE extension
# OR via CLI:
pip install platformio
```

### 2. Build Firmware
```bash
cd d:\IOTPROJECTS\pandaV0.1
platformio run
```

### 3. Upload Firmware
```bash
# Connect ESP32-CAM in programming mode (GPIO 0 → GND)
# Update COM port in platformio.ini if needed
platformio run --target upload
```

### 4. Upload SPIFFS Filesystem
```bash
platformio run --target uploadfs
```

### 5. Monitor Serial Output
```bash
platformio device monitor
```

---

## 🛠️ Alternative: Arduino IDE

### Setup
1. Install [Arduino IDE](https://www.arduino.cc/en/software)
2. Add ESP32 board support:
   - **File → Preferences → Additional Board Manager URLs**:
     ```
     https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
     ```
   - **Tools → Board → Boards Manager** → Search "ESP32" → Install

3. Install Libraries (via Library Manager):
   - ESPAsyncWebServer (by me-no-dev)
   - AsyncTCP (by me-no-dev)
   - ArduinoJson (v6.x)

### Build & Upload
1. **Board**: AI-Thinker ESP32-CAM
2. **Upload Speed**: 921600
3. **Flash Frequency**: 80MHz
4. **Partition Scheme**: Default 4MB with SPIFFS
5. Open `pandaV0.1.ino` and upload

### Upload SPIFFS (Arduino IDE)
1. Install [ESP32 Sketch Data Upload](https://github.com/me-no-dev/arduino-esp32fs-plugin)
2. Place `data/index.html` in `data/` folder
3. **Tools → ESP32 Sketch Data Upload**

---

## 🔒 Safety & Attack Configuration

### Attack Code is DISABLED by Default
All attack functions (deauth, evil twin) are **compile-time disabled** via:
```cpp
// In src/config.h
#ifndef DISABLE_ATTACKS
#define DISABLE_ATTACKS 1  // 1 = disabled, 0 = enabled
#endif
```

### Enabling Attacks (Use Responsibly!)

**Method 1**: Edit `platformio.ini`
```ini
build_flags = 
    -DDISABLE_ATTACKS=0  ; Enable attacks
```

**Method 2**: Edit `src/config.h`
```cpp
#define DISABLE_ATTACKS 0  // Change to 0
```

**⚠️ WARNING**: Only enable on **isolated test networks** you own. Verify local laws first.

---

## 📡 Usage

### 1. Connect to ESP32
- **SSID**: `ESP32-Pentest`
- **Password**: `pentest123`

### 2. Access Web Interface
- Open browser: `http://192.168.4.1`

### 3. Features
- **Scan Networks**: Auto-refreshes every 5 seconds
- **Camera Stream**: Real-time MJPEG at `/stream`
- **Attack Controls** (if enabled):
  - Select target network → Start Deauth
  - Clone network → Start Evil Twin AP

---

## 📁 Project Structure

```
pandaV0.1/
├── platformio.ini          # PlatformIO config
├── pandaV0.1.ino           # Arduino IDE compatibility (backup)
├── data/
│   └── index.html          # Web UI (upload via SPIFFS)
├── src/
│   ├── main.cpp            # Main entry point (PlatformIO)
│   ├── config.h            # Global constants & DISABLE_ATTACKS guard
│   ├── webserver.h/cpp     # AsyncWebServer, WebSocket, camera stream
│   ├── deauth.h/cpp        # Deauth attack module (guarded)
│   ├── eviltwin.h/cpp      # Evil Twin AP module (guarded)
│   ├── scanner.h/cpp       # Network scanner & JSON broadcast
│   ├── network.h/cpp       # WiFi helpers (AP/STA mode)
│   └── utils.h/cpp         # Utility functions
└── README.md               # This file
```

---

## 🐛 Troubleshooting

### Camera Init Failed
- Check connections (camera ribbon cable)
- Verify board variant (AI-Thinker vs others have different pins)

### Upload Failed
- GPIO 0 must be grounded during upload
- Try lower baud rate (115200 instead of 921600)
- Press RESET button after upload starts

### SPIFFS Mount Failed
- Re-upload filesystem: `platformio run --target uploadfs`
- Check partition scheme (needs SPIFFS partition)

### WebSocket Not Connecting
- Verify SPIFFS uploaded (index.html must be served)
- Check browser console for errors
- Try clearing browser cache

### Attack Commands Do Nothing
- Verify `DISABLE_ATTACKS=0` was set **before** compilation
- Check Serial Monitor for "attack disabled" messages
- Rebuild project after changing flag

---

## 📜 License & Legal

**FOR EDUCATIONAL AND AUTHORIZED TESTING ONLY**

- Unauthorized network interference is **illegal** (Computer Fraud and Abuse Act, wiretapping laws, etc.)
- Use only on networks you own or have **explicit written permission** to test
- Author assumes no liability for misuse

---

## 🔗 Dependencies

- [ESPAsyncWebServer](https://github.com/me-no-dev/ESPAsyncWebServer)
- [AsyncTCP](https://github.com/me-no-dev/AsyncTCP)
- [ArduinoJson](https://arduinojson.org/)
- ESP32 Arduino Core

---

## 📞 Support

For issues or questions:
1. Check Serial Monitor output (115200 baud)
2. Verify all dependencies installed
3. Review `platformio.ini` COM port settings
4. Ensure ESP32-CAM is genuine AI-Thinker model

---

**Last Updated**: January 2026  
**Version**: 1.0 (Modular)
