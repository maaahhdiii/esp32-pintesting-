#pragma once

#include <stdint.h>

void deauth_startAttack(const uint8_t* bssid, const uint8_t* client, int channel, unsigned long duration = 30000);
void deauth_sendFrame();
void deauth_stopAttack();

bool deauth_isActive();
bool deauth_shouldAutoStop();
uint32_t deauth_getPacketsSent();
