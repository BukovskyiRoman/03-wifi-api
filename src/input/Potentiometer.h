#pragma once

#include <Arduino.h>

class Potentiometer {
public:
    explicit Potentiometer(uint8_t pin, uint8_t samples = 20);

    void begin();

    int readRaw();
    int readFiltered();

    int mapToInterval(
        int rawValue,
        int minInterval,
        int maxInterval
    );

private:
    uint8_t pin;
    uint8_t samplesCount;

    int* samples;
    int sampleIndex;

    long samplesSum;

    bool initialized;

    void initializeSamples(int initialValue);
};