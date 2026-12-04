#pragma once

#include <Arduino.h>

namespace Config {

    // OLED
    constexpr uint8_t SCREEN_WIDTH = 128;
    constexpr uint8_t SCREEN_HEIGHT = 64;
    constexpr uint8_t SCREEN_ADDRESS = 0x3C;
    constexpr int OLED_RESET = -1;

    constexpr uint8_t OLED_SDA = 21;
    constexpr uint8_t OLED_SCL = 22;

    // LEDs
    constexpr uint8_t LED_RED = 2;
    constexpr uint8_t LED_YELLOW = 16;
    constexpr uint8_t LED_GREEN = 17;
    constexpr uint8_t LED_BLUE = 19;
    constexpr uint8_t LED_WHITE = 18;

    // Input
    constexpr uint8_t BUTTON_PIN = 25;
    constexpr uint8_t POT_PIN = 34;

    constexpr unsigned long BUTTON_DEBOUNCE_MS = 50;

    // Potentiometer
    constexpr uint16_t ADC_MIN = 0;
    constexpr uint16_t ADC_MAX = 4095;

    constexpr uint8_t POT_SAMPLES = 20;

    // Animation
    constexpr unsigned long ANIMATION_MIN_INTERVAL_MS = 20;
    constexpr unsigned long ANIMATION_MAX_INTERVAL_MS = 500;

    // Network
    constexpr unsigned long HTTP_TIMEOUT_MS = 10000;

    constexpr char JOKE_API_URL[] =
        "https://v2.jokeapi.dev/joke/Programming";
}