#pragma once

enum class DisplayMode {
    Animation,
    Loading,
    Joke,
    Error
};

struct AppState {
    DisplayMode mode = DisplayMode::Animation;

    int animationInterval = 50;

    bool wifiConnected = false;

    bool jokeAvailable = false;
};