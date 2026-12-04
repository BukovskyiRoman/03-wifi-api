#include "DisplayManager.h"
#include "../config/Config.h"

DisplayManager::DisplayManager()
    : display(
        Config::SCREEN_WIDTH,
        Config::SCREEN_HEIGHT,
        &Wire,
        Config::OLED_RESET
    ) {
}

bool DisplayManager::begin() {
    Wire.begin(Config::OLED_SDA, Config::OLED_SCL);

    if (!display.begin(
            SSD1306_SWITCHCAPVCC,
            Config::SCREEN_ADDRESS
        )) {
        return false;
    }

    display.setRotation(0);
    display.clearDisplay();
    display.display();

    return true;
}

void DisplayManager::clear() {
    display.clearDisplay();
    display.display();
}

void DisplayManager::renderFrame(const uint8_t* bitmap) {
    display.clearDisplay();

    display.drawBitmap(
        0,
        0,
        bitmap,
        Config::SCREEN_WIDTH,
        Config::SCREEN_HEIGHT,
        SSD1306_WHITE
    );

    display.display();
}

void DisplayManager::showLoadingText(const char* text) {
    display.clearDisplay();

    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setTextWrap(true);

    display.setCursor(0, 0);
    display.println(text);

    display.display();
}

void DisplayManager::showError(const char* text) {
    display.clearDisplay();

    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setTextWrap(true);

    display.setCursor(0, 0);
    display.println("ERROR:");
    display.println();
    display.println(text);

    display.display();
}

void DisplayManager::showJoke(const char* text) {
    display.clearDisplay();

    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setTextWrap(true);

    display.setCursor(0, 0);
    drawWrappedText(text);

    display.display();
}

void DisplayManager::showWiFiStatus(bool connected) {
    display.clearDisplay();

    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);

    if (connected) {
        display.println("WiFi connected");
    } else {
        display.println("WiFi disconnected");
    }

    display.display();
}

void DisplayManager::drawWrappedText(const char* text) {
    display.println(text);
}