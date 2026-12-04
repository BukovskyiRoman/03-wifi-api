#pragma once

#include <Arduino.h>

class LedController {
public:
    void begin();

    void setAnimationInterval(unsigned long intervalMs);

    void turnOff();
    void setWhiteOn();

private:
    uint8_t redPin = 2;
    uint8_t yellowPin = 16;
    uint8_t greenPin = 17;
    uint8_t bluePin = 19;
    uint8_t whitePin = 18;

    void setLevel(uint8_t level);
};