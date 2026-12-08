#pragma once

#include <cstdint>

// The network-loss reboot decision, kept apart from main.cpp so it can be tested without
// hardware. See loop() for the caller; HeapWatchdog.h is the sibling.
//
// At boot a node that cannot join WiFi reboots (wifi_timeout), but once it is running nothing
// restarts it when WiFi or the MQTT broker goes away and does not come back: the MQTT client
// retries every few seconds forever. A node on a flaky AP can sit offline until someone
// power-cycles it, and nothing external can repair a node that is off the network.
//
// `lostTicks` is caller-owned state: consecutive slow-loop ticks (5 s each) with WiFi or MQTT
// down. Any healthy tick resets it, so a node that drops and recovers never accumulates toward
// a reboot. `timeoutTicks` of 0 disables the watchdog.
inline bool netWatchdogTick(bool online, bool mqttConnected, uint32_t timeoutTicks, uint32_t &lostTicks) {
    if (timeoutTicks == 0 || (online && mqttConnected)) {
        lostTicks = 0;
        return false;
    }
    if (lostTicks < UINT32_MAX) lostTicks++;
    return lostTicks >= timeoutTicks;
}
