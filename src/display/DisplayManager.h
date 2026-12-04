#pragma once

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include "../core/AppState.h"

class DisplayManager {
public:
    DisplayManager();

    bool begin();

    void clear();
    void renderFrame(const uint8_t* bitmap);

    void showLoadingText(const char* text);
    void showError(const char* text);
    void showJoke(const char* text);

    void showWiFiStatus(bool connected);

private:
    Adafruit_SSD1306 display;

    void drawWrappedText(const char* text);
};