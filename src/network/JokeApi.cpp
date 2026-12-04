#include "JokeApi.h"

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

#include "../config/Config.h"

JokeResult JokeApi::fetch() {
    JokeResult result{};

    result.success = false;

    if (WiFi.status() != WL_CONNECTED) {
        setError(result, "WiFi disconnected");
        return result;
    }

    WiFiClientSecure client;
    HTTPClient http;

    // Development only: TLS certificate verification is disabled.
    client.setInsecure();

    http.setTimeout(Config::HTTP_TIMEOUT_MS);

    if (!http.begin(client, Config::JOKE_API_URL)) {
        setError(result, "HTTP initialization failed");
        return result;
    }

    const int httpCode = http.GET();

    if (httpCode != HTTP_CODE_OK) {
        snprintf(
            result.error,
            sizeof(result.error),
            "HTTP error: %d",
            httpCode
        );

        http.end();
        return result;
    }

    const String response = http.getString();

    http.end();

    JsonDocument doc;

    const DeserializationError jsonError =
        deserializeJson(doc, response);

    if (jsonError) {
        setError(result, "JSON parsing failed");
        return result;
    }

    if (doc["error"] | false) {
        setError(result, "API returned an error");
        return result;
    }

    const char* type = doc["type"] | "";

    if (strcmp(type, "single") == 0) {
        const char* joke = doc["joke"] | "";

        snprintf(
            result.text,
            sizeof(result.text),
            "%s",
            joke
        );
    }
    else if (strcmp(type, "twopart") == 0) {
        const char* setup = doc["setup"] | "";
        const char* delivery = doc["delivery"] | "";

        snprintf(
            result.text,
            sizeof(result.text),
            "%s\n%s",
            setup,
            delivery
        );
    }
    else {
        setError(result, "Unknown joke type");
        return result;
    }

    result.success = true;

    return result;
}

void JokeApi::setError(
    JokeResult& result,
    const char* message
) {
    result.success = false;

    snprintf(
        result.error,
        sizeof(result.error),
        "%s",
        message
    );
}