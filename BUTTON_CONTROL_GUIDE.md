# 🎮 ESP32-CAM Button Control Guide

## Hardware Setup
- **IO0 Button**: Built-in button on ESP32-CAM (boot button)
- **LED Flash**: GPIO 4 - Built-in flash LED

## Mode Switching

### How It Works
Press the **IO0 button** to toggle between two modes:

### 📡 AP MODE (Default)
- **LED Indication**: 2 slow flashes (300ms each)
- **Status**: Web interface **ACTIVE**
- **WiFi**: ESP32-CAM broadcasts "ESP32-CAM" network
- **Access**: Connect and visit http://192.168.4.1
- **Features**: 
  - Camera streaming
  - Network scanning
  - Attack configuration (but attacks won't work in this mode)

### ⚔️ ATTACK MODE
- **LED Indication**: 3 fast flashes (150ms each)
- **Status**: Web interface **DISABLED**
- **WiFi**: AP shuts down, switches to STA mode
- **Duration**: Runs for 60 seconds then auto-returns to AP mode
- **Features**:
  - ✅ Deauth attacks (ENABLED)
  - ❌ MITM (DISABLED by default)
  - ✅ Packet monitoring (ENABLED)

## Usage Workflow

1. **Power on ESP32-CAM**
   - Boots into AP MODE
   - 1 long flash (500ms) indicates boot complete
   - Connect to "ESP32-CAM" WiFi (password: panda1234)

2. **Configure via Web Interface** (AP MODE)
   - Access http://192.168.4.1
   - View camera, scan networks
   - Plan your attack

3. **Press IO0 Button**
   - ESP32 switches to ATTACK MODE
   - 3 fast flashes confirm switch
   - WiFi disconnects (this is normal)
   - Deauth attacks now work!

4. **Wait for Auto-Return**
   - After 60 seconds, ESP32 returns to AP MODE
   - 2 slow flashes confirm switch back
   - Reconnect to "ESP32-CAM" WiFi
   - View results in serial monitor

5. **Manual Return (Optional)**
   - Press IO0 button again while in ATTACK MODE
   - Immediately returns to AP MODE

## Why This Design?

**Problem**: ESP32 cannot send raw 802.11 deauth frames while hosting an Access Point (hardware limitation)

**Solution**: Physical button toggles between:
- **AP Mode**: Web interface for configuration
- **Attack Mode**: No AP = deauth attacks work

## Serial Monitor Output

```
ESP32 Pentest Suite v2.0 (Button Control)

🔴 Button pressed: Switching to ATTACK MODE
=== MODE SWITCH: AP -> ATTACK ===
Stopping web server and AP...
Attack mode activated
⚔️ ATTACK MODE ACTIVE - Web interface disabled

[After 60 seconds...]

Attack duration reached (60 seconds)
=== MODE SWITCH: ATTACK -> AP ===
AP mode restored
SSID: ESP32-CAM
IP: 192.168.4.1
📡 AP MODE ACTIVE - Web interface enabled
```

## Customization

To change attack settings, edit `src/main.cpp` in the `handleButtonPress()` function:

```cpp
config.attackDuration = 60;      // Duration in seconds
config.deauthEnabled = true;     // Enable/disable deauth
config.mitmEnabled = false;      // Enable/disable MITM
config.monitoringEnabled = true; // Enable/disable monitoring
```

## Troubleshooting

### Button not responding?
- Check debounce timing (default 50ms)
- Ensure button is IO0 (GPIO 0)
- Look for serial output when pressing

### LED not flashing?
- LED is GPIO 4 (flash LED)
- Check LED is functional
- Try increasing flash duration in code

### Mode not switching?
- Check serial monitor for error messages
- Ensure mode_init() is called in setup()
- Verify WiFi settings in config.h

## Safety Notes

⚠️ **Legal Warning**: Deauth attacks are **ILLEGAL** without authorization
- Only use on networks you own
- Testing on public networks = criminal offense
- This is for educational purposes only
