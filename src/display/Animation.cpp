#include "Animation.h"
#include "frames.h"

uint16_t Animation::getFrameCount(DisplayMode mode) const {
    if (mode == DisplayMode::Loading) {
        return sizeof(loadingFrames) / sizeof(loadingFrames[0]);
    }

    return sizeof(animationFrames) / sizeof(animationFrames[0]);
}

const uint8_t* Animation::getNextFrame(DisplayMode mode) {
    if (mode == DisplayMode::Loading) {
        const uint16_t frameCount = getFrameCount(mode);

        const uint8_t* frame = loadingFrames[loadingFrameIndex];

        loadingFrameIndex = (loadingFrameIndex + 1) % frameCount;

        return frame;
    }

    const uint16_t frameCount = getFrameCount(DisplayMode::Animation);

    const uint8_t* frame = animationFrames[animationFrameIndex];

    animationFrameIndex = (animationFrameIndex + 1) % frameCount;

    return frame;
}

void Animation::reset() {
    animationFrameIndex = 0;
    loadingFrameIndex = 0;
}