#include "WiFiManager.h"
#include "../../include/secrets.h"

void WiFiService::begin() {
    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    Serial.println("WiFi connection started");
}

bool WiFiService::isConnected() const {
    return WiFi.status() == WL_CONNECTED;
}

void WiFiService::update() {
    if (isConnected()) {
        return;
    }

    const unsigned long now = millis();

    if (now - lastReconnectAttempt >= RECONNECT_INTERVAL_MS) {
        lastReconnectAttempt = now;

        Serial.println("Trying to reconnect to WiFi...");
        WiFi.reconnect();
    }
}

IPAddress WiFiService::getIP() const {
    return WiFi.localIP();
}