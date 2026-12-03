#ifndef QUADRAPP_CONFIG_H
#define QUADRAPP_CONFIG_H

/**
 * Network, sensor identities and pins of the node.
 *
 * To change the edge URL or the key without committing them, create src/Secrets.h (ignored by
 * git) and #define EDGE_URL, EDGE_API_KEY, WIFI_SSID or WIFI_PASSWORD there.
 */

#if __has_include("Secrets.h")
#include "Secrets.h"
#endif

#ifndef WIFI_SSID
#define WIFI_SSID "Wokwi-GUEST"  // open network of the simulator
#endif
#ifndef WIFI_PASSWORD
#define WIFI_PASSWORD ""
#endif
// Public edge deployed on the Quadrapp EC2 (behind Caddy). For a local edge use
// http://host.wokwi.internal:5001/api/v1/sensor-readings (Wokwi Private Gateway), never localhost.
#ifndef EDGE_URL
#define EDGE_URL "https://edge.54-198-188-252.sslip.io/api/v1/sensor-readings"
#endif
// Must match EDGE_DEVICE_API_KEY of the edge. The deployed edge uses its own key: define it in src/Secrets.h.
#ifndef EDGE_API_KEY
#define EDGE_API_KEY "dev-device-key"
#endif

namespace config {

struct SpaceConfig {
    const char* sensorId;
    int trigPin;
    int echoPin;
    int greenPin;
    int redPin;
};

struct PassConfig {
    const char* sensorId;
    const char* direction;
    int pin;
};

constexpr int SPACE_COUNT = 4;
constexpr SpaceConfig SPACES[SPACE_COUNT] = {
    {"demo-ss-n1-01", 13, 34, 16, 4},
    {"demo-ss-n1-02", 14, 35, 17, 5},
    {"demo-ss-n1-03", 27, 32, 18, 23},
    {"demo-ss-n1-04", 26, 33, 19, 25},
};

constexpr int PASS_COUNT = 2;
constexpr PassConfig PASSES[PASS_COUNT] = {
    {"demo-ps-01", "IN", 36},   // VP
    {"demo-ps-02", "OUT", 39},  // VN
};

constexpr int LCD_SDA = 21;
constexpr int LCD_SCL = 22;
constexpr int LCD_ADDRESS = 0x27;

constexpr unsigned long RANGING_INTERVAL_MS = 250;  // one ultrasonic sensor at a time
constexpr unsigned long SAMPLE_INTERVAL_MS = 2000;  // the edge expects a sample every 1-2 s
constexpr unsigned long HEARTBEAT_INTERVAL_MS = 60000;
constexpr unsigned long EDGE_LOST_AFTER_MS = 10000;
constexpr int HTTP_TIMEOUT_MS = 4000;
constexpr int PASS_QUEUE_LENGTH = 32;

}  // namespace config

#endif
