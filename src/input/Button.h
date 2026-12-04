#pragma once

#include <Arduino.h>

class Button {
public:
    explicit Button(uint8_t pin, unsigned long debounceMs = 50);

    void begin();

    // Returns true only when a stable press is detected
    bool wasPressed();

    // Returns true only when a stable release is detected
    bool wasReleased();

    bool isPressed() const;

private:
    uint8_t pin;

    unsigned long debounceMs;
    unsigned long lastDebounceTime;

    bool lastRawState;
    bool stableState;

    bool pressedEvent;
    bool releasedEvent;

    void update();
};