#pragma once

enum class EventType {
    ButtonPressed,
    ButtonReleased,

    SpeedChanged,

    JokeRequested,
    JokeReceived,
    JokeFailed,

    WiFiConnected,
    WiFiDisconnected
};

struct AppEvent {
    EventType type;
    int value;
};