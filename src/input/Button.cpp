#include "Button.h"

Button::Button(uint8_t pin, unsigned long debounceMs)
    : pin(pin),
      debounceMs(debounceMs),
      lastDebounceTime(0),
      lastRawState(HIGH),
      stableState(HIGH),
      pressedEvent(false),
      releasedEvent(false) {
}

void Button::begin() {
    pinMode(pin, INPUT_PULLUP);

    lastRawState = digitalRead(pin);
    stableState = lastRawState;

    lastDebounceTime = millis();
}

void Button::update() {
    pressedEvent = false;
    releasedEvent = false;

    const unsigned long now = millis();
    const bool rawState = digitalRead(pin);

    if (rawState != lastRawState) {
        lastRawState = rawState;
        lastDebounceTime = now;
    }

    if (now - lastDebounceTime >= debounceMs) {
        if (rawState != stableState) {
            stableState = rawState;

            if (stableState == LOW) {
                pressedEvent = true;
            } else {
                releasedEvent = true;
            }
        }
    }
}

bool Button::wasPressed() {
    update();
    return pressedEvent;
}

bool Button::wasReleased() {
    update();
    return releasedEvent;
}

bool Button::isPressed() const {
    return stableState == LOW;
}