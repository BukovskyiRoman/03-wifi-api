#pragma once

#include <Arduino.h>
#include "../core/AppState.h"

class Animation {
public:
    void reset();

    const uint8_t* getNextFrame(DisplayMode mode);

    uint16_t getFrameCount(DisplayMode mode) const;

private:
    uint16_t animationFrameIndex = 0;
    uint16_t loadingFrameIndex = 0;
};