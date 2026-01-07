#ifndef MODE_MANAGER_H
#define MODE_MANAGER_H

#include <Arduino.h>

// Mode Manager - Handles switching between AP and Attack modes
enum SystemMode {
  MODE_AP,      // Access Point mode - Web interface active
  MODE_ATTACK   // Attack mode - Deauth/MITM active, no web
};

void mode_init();
void mode_switchTo(SystemMode newMode);
SystemMode mode_getCurrent();
SystemMode mode_getCurrentMode();  // Alias for mode_getCurrent()
bool mode_isAttackMode();
void mode_loop();  // Call from main loop to handle auto-switching

// Attack configuration
struct AttackConfig {
  bool deauthEnabled;
  bool mitmEnabled;
  bool monitoringEnabled;
  String targetSSID;
  String targetBSSID;
  int targetChannel;
  uint32_t attackDuration;  // seconds, 0 = infinite
};

void mode_setAttackConfig(const AttackConfig& config);
AttackConfig mode_getAttackConfig();

#endif
