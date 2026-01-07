#ifndef MITM_H
#define MITM_H

#include <Arduino.h>

// MITM Attack Module
void mitm_init();
void mitm_startAttack(const String& targetSSID, const String& targetBSSID, int channel);
void mitm_stopAttack();
bool mitm_isActive();
uint32_t mitm_getCapturedCredentials();
String mitm_getMonitoringData();

// DNS Spoofing
void mitm_enableDNSSpoofing(const String& targetDomain, const String& spoofIP);
void mitm_disableDNSSpoofing();

// Packet monitoring
void mitm_startMonitoring();
void mitm_stopMonitoring();
void mitm_getPacketStats(uint32_t& httpCount, uint32_t& httpsCount, uint32_t& dnsCount);

#endif
