#include "Potentiometer.h"

Potentiometer::Potentiometer(uint8_t pin, uint8_t samples)
    : pin(pin),
      samplesCount(samples),
      samples(nullptr),
      sampleIndex(0),
      samplesSum(0),
      initialized(false) {
}

void Potentiometer::begin() {
    if (samplesCount == 0) {
        samplesCount = 1;
    }

    samples = new int[samplesCount];

    const int initialValue = analogRead(pin);

    initializeSamples(initialValue);
}

void Potentiometer::initializeSamples(int initialValue) {
    samplesSum = 0;

    for (int i = 0; i < samplesCount; i++) {
        samples[i] = initialValue;
        samplesSum += initialValue;
    }

    sampleIndex = 0;
    initialized = true;
}

int Potentiometer::readRaw() {
    return analogRead(pin);
}

int Potentiometer::readFiltered() {
    if (!initialized) {
        begin();
    }

    const int rawValue = analogRead(pin);

    samplesSum -= samples[sampleIndex];
    samples[sampleIndex] = rawValue;
    samplesSum += rawValue;

    sampleIndex = (sampleIndex + 1) % samplesCount;

    return samplesSum / samplesCount;
}

int Potentiometer::mapToInterval(
    int rawValue,
    int minInterval,
    int maxInterval
) {
    rawValue = constrain(rawValue, 0, 4095);

    // Low ADC = slow animation
    // High ADC = fast animation
    return map(rawValue, 0, 4095, maxInterval, minInterval);
}