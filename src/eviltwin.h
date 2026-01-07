#pragma once

#include <Arduino.h>

void eviltwin_startAP(const String &ssid, const String &password, int channel, bool hidden);
void eviltwin_stopAP();
