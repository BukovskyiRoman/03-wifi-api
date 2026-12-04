#pragma once

#include <Arduino.h>

constexpr size_t JOKE_MAX_LENGTH = 256;

struct JokeResult {
    bool success;
    char text[JOKE_MAX_LENGTH];
    char error[100];
};

class JokeApi {
public:
    JokeResult fetch();

private:
    void setError(JokeResult& result, const char* message);
};