#include "LedController.h"
#include "../config/Config.h"

void LedController::begin() {
    redPin = Config::LED_RED;
    yellowPin = Config::LED_YELLOW;
    greenPin = Config::LED_GREEN;
    bluePin = Config::LED_BLUE;
    whitePin = Config::LED_WHITE;

    pinMode(redPin, OUTPUT);
    pinMode(yellowPin, OUTPUT);
    pinMode(greenPin, OUTPUT);
    pinMode(bluePin, OUTPUT);
    pinMode(whitePin, OUTPUT);

    turnOff();
}

void LedController::setAnimationInterval(unsigned long intervalMs) {
    const unsigned long minInterval =
        Config::ANIMATION_MIN_INTERVAL_MS;

    const unsigned long maxInterval =
        Config::ANIMATION_MAX_INTERVAL_MS;

    intervalMs = constrain(intervalMs, minInterval, maxInterval);

    // Convert interval into 0..100
    const int level = map(intervalMs, maxInterval, minInterval, 0, 100);

    setLevel(level);
}

void LedController::setLevel(uint8_t level) {
    digitalWrite(whitePin, HIGH);

    if (level > 80) {
        digitalWrite(redPin, LOW);
        digitalWrite(yellowPin, LOW);
        digitalWrite(greenPin, LOW);
        digitalWrite(bluePin, LOW);
    }
    else if (level > 60) {
        digitalWrite(redPin, LOW);
        digitalWrite(yellowPin, LOW);
        digitalWrite(greenPin, LOW);
        digitalWrite(bluePin, HIGH);
    }
    else if (level > 40) {
        digitalWrite(redPin, LOW);
        digitalWrite(yellowPin, LOW);
        digitalWrite(greenPin, HIGH);
        digitalWrite(bluePin, HIGH);
    }
    else if (level > 20) {
        digitalWrite(redPin, LOW);
        digitalWrite(yellowPin, HIGH);
        digitalWrite(greenPin, HIGH);
        digitalWrite(bluePin, HIGH);
    }
    else {
        digitalWrite(redPin, HIGH);
        digitalWrite(yellowPin, HIGH);
        digitalWrite(greenPin, HIGH);
        digitalWrite(bluePin, HIGH);
    }
}

void LedController::turnOff() {
    digitalWrite(redPin, LOW);
    digitalWrite(yellowPin, LOW);
    digitalWrite(greenPin, LOW);
    digitalWrite(bluePin, LOW);
    digitalWrite(whitePin, LOW);
}

void LedController::setWhiteOn() {
    digitalWrite(whitePin, HIGH);
}