#ifndef QUADRAPP_EDGE_CLIENT_H
#define QUADRAPP_EDGE_CLIENT_H

#include <Arduino.h>
#include <HTTPClient.h>
#include <WiFiClient.h>
#include <WiFiClientSecure.h>

enum class SpaceState { UNKNOWN, FREE, OCCUPIED };

struct EdgeAnswer {
    /** RETRY only when the edge cannot have recorded the reading. */
    enum Delivery { ACCEPTED, REFUSED, RETRY };
    Delivery delivery;
    SpaceState state;
};

/** The only class that knows the HTTP contract of the edge (POST /api/v1/sensor-readings). */
class EdgeClient {
public:
    EdgeClient(const char* url, const char* apiKey);
    EdgeAnswer sendSpace(const char* sensorId, float distanceCm);
    EdgeAnswer sendPass(const char* sensorId, const char* direction);
    EdgeAnswer sendHeartbeat(const char* sensorId);

private:
    EdgeAnswer post(const String& body);

    const char* url;
    const char* apiKey;
    const bool secure;
    // Declared before http, which closes them when destroyed.
    WiFiClient plainClient;
    WiFiClientSecure secureClient;
    HTTPClient http;  // kept to reuse the connection: a TLS handshake per reading is too slow
};

#endif
