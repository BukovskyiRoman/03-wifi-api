#include <Arduino.h>

#include "config/Config.h"
#include "core/AppState.h"

#include "input/Button.h"
#include "input/Potentiometer.h"

#include "hardware/LedController.h"

#include "display/DisplayManager.h"
#include "display/Animation.h"

#include "network/WiFiManager.h"
#include "network/JokeApi.h"


// ============================================================
// MODULES
// ============================================================

Button button(
    Config::BUTTON_PIN,
    Config::BUTTON_DEBOUNCE_MS
);

Potentiometer potentiometer(
    Config::POT_PIN,
    Config::POT_SAMPLES
);

LedController ledController;

DisplayManager displayManager;

Animation animation;

WiFiService wifiService;

JokeApi jokeApi;


// ============================================================
// APPLICATION STATE
// ============================================================

DisplayMode displayMode = DisplayMode::Animation;

unsigned long animationIntervalMs = 100;

unsigned long lastAnimationUpdate = 0;


// ============================================================
// FUNCTION DECLARATIONS
// ============================================================

void handleButton();
void updateAnimation();
void updatePotentiometer();
void handleJokeRequest();


// ============================================================
// SETUP
// ============================================================

void setup() {
    Serial.begin(115200);

    Serial.println();
    Serial.println("================================");
    Serial.println("ESP32 OLED PROJECT");
    Serial.println("================================");

    // Initialize hardware

    button.begin();

    potentiometer.begin();

    ledController.begin();

    if (!displayManager.begin()) {
        Serial.println("OLED initialization failed");

        while (true) {
            delay(1000);
        }
    }

    // Initialize WiFi

    wifiService.begin();

    // Initial display state

    animation.reset();

    displayMode = DisplayMode::Animation;

    Serial.println("System initialized");
}


// ============================================================
// LOOP
// ============================================================

void loop() {
    handleButton();

    updatePotentiometer();

    wifiService.update();

    updateAnimation();
}


// ============================================================
// BUTTON
// ============================================================

void handleButton() {
    if (!button.wasPressed()) {
        return;
    }

    Serial.println("Button pressed");

    switch (displayMode) {
        case DisplayMode::Animation:
            handleJokeRequest();
            break;

        case DisplayMode::Joke:
        case DisplayMode::Error:
            displayMode = DisplayMode::Animation;
            animation.reset();
            break;

        case DisplayMode::Loading:
            // Ignore button during loading
            break;
    }
}


// ============================================================
// JOKE REQUEST
// ============================================================

void handleJokeRequest() {
    displayMode = DisplayMode::Loading;

    animation.reset();

    displayManager.showLoadingText("Loading joke...");

    Serial.println("Fetching joke...");

    JokeResult result = jokeApi.fetch();

    if (result.success) {
        displayMode = DisplayMode::Joke;

        Serial.println("Joke received:");
        Serial.println(result.text);

        displayManager.showJoke(result.text);
    }
    else {
        displayMode = DisplayMode::Error;

        Serial.println("Joke request failed:");
        Serial.println(result.error);

        displayManager.showError(result.error);
    }
}


// ============================================================
// POTENTIOMETER
// ============================================================

void updatePotentiometer() {
    const int potValue = potentiometer.readFiltered();

    animationIntervalMs = potentiometer.mapToInterval(
        potValue,
        Config::ANIMATION_MIN_INTERVAL_MS,
        Config::ANIMATION_MAX_INTERVAL_MS
    );

    ledController.setAnimationInterval(animationIntervalMs);
}


// ============================================================
// ANIMATION
// ============================================================

void updateAnimation() {
    if (
        displayMode != DisplayMode::Animation &&
        displayMode != DisplayMode::Loading
    ) {
        return;
    }

    const unsigned long now = millis();

    if (now - lastAnimationUpdate < animationIntervalMs) {
        return;
    }

    lastAnimationUpdate = now;

    const uint8_t* frame = animation.getNextFrame(displayMode);

    displayManager.renderFrame(frame);
}