#include "EdgeClient.h"

#include <ArduinoJson.h>
#include <WiFi.h>

#include "Config.h"

namespace {
JsonDocument newReading(const char* sensorId, const char* kind) {
    JsonDocument document;
    document["sensorId"] = sensorId;
    document["kind"] = kind;
    document["rssi"] = WiFi.RSSI();
    return document;
}

String toJson(const JsonDocument& document) {
    String body;
    serializeJson(document, body);
    return body;
}

SpaceState parseState(const char* value) {
    if (strcmp(value, "FREE") == 0) return SpaceState::FREE;
    if (strcmp(value, "OCCUPIED") == 0) return SpaceState::OCCUPIED;
    return SpaceState::UNKNOWN;
}
}  // namespace

EdgeClient::EdgeClient(const char* url, const char* apiKey)
    : url(url), apiKey(apiKey), secure(String(url).startsWith("https://")) {
    // Simulation only: the certificate is not checked. A real node must pin the CA.
    secureClient.setInsecure();
    http.setReuse(true);
}

EdgeAnswer EdgeClient::sendSpace(const char* sensorId, float distanceCm) {
    JsonDocument document = newReading(sensorId, "SPACE");
    document["distanceCm"] = roundf(distanceCm * 10) / 10;
    return post(toJson(document));
}

EdgeAnswer EdgeClient::sendPass(const char* sensorId, const char* direction) {
    JsonDocument document = newReading(sensorId, "PASS");
    document["direction"] = direction;
    return post(toJson(document));
}

EdgeAnswer EdgeClient::sendHeartbeat(const char* sensorId) {
    return post(toJson(newReading(sensorId, "HEARTBEAT")));
}

EdgeAnswer EdgeClient::post(const String& body) {
    const bool ready = secure ? http.begin(secureClient, url) : http.begin(plainClient, url);
    if (!ready) {
        Serial.println("[edge] invalid EDGE_URL");
        return {EdgeAnswer::REFUSED, SpaceState::UNKNOWN};
    }
    http.setConnectTimeout(config::HTTP_TIMEOUT_MS);
    http.setTimeout(config::HTTP_TIMEOUT_MS);
    http.addHeader("Content-Type", "application/json");
    http.addHeader("X-API-Key", apiKey);
    const int status = http.POST(body);
    const String response = status > 0 ? http.getString() : HTTPClient::errorToString(status);
    http.end();

    if (status == 202) {
        JsonDocument answer;
        if (deserializeJson(answer, response)) {
            return {EdgeAnswer::ACCEPTED, SpaceState::UNKNOWN};
        }
        const char* state = answer["state"] | "";
        if (answer["forwarded"] | false) {
            const char* sensorId = answer["sensorId"] | "";
            const char* reason = answer["reason"] | "";
            Serial.printf("[edge] %s -> %s %s\n", sensorId, reason, state);
        }
        return {EdgeAnswer::ACCEPTED, parseState(state)};
    }

    Serial.printf("[edge] HTTP %d: %s | %s\n", status, response.c_str(), body.c_str());
    // After any other failure (a read timeout) the edge may have recorded the reading: sending it
    // again would count the same vehicle twice.
    const bool notRecorded = status == HTTPC_ERROR_CONNECTION_REFUSED ||
                             status == HTTPC_ERROR_SEND_HEADER_FAILED ||
                             status == HTTPC_ERROR_SEND_PAYLOAD_FAILED ||
                             status == HTTP_CODE_BAD_GATEWAY || status == HTTP_CODE_SERVICE_UNAVAILABLE;
    return {notRecorded ? EdgeAnswer::RETRY : EdgeAnswer::REFUSED, SpaceState::UNKNOWN};
}
