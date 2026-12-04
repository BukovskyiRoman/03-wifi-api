#pragma once

#include <Arduino.h>
#include <WiFi.h>

class WiFiService {
public:
    void begin();

    bool isConnected() const;

    void update();

    IPAddress getIP() const;

private:
    unsigned long lastReconnectAttempt = 0;

    static constexpr unsigned long RECONNECT_INTERVAL_MS = 5000;
};