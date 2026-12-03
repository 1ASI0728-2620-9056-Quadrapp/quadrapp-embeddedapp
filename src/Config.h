#ifndef QUADRAPP_CONFIG_H
#define QUADRAPP_CONFIG_H

/**
 * Network, sensor identities and pins of the node.
 *
 * To change the edge URL or the key without committing them, create src/Secrets.h (ignored by
 * git) and #define EDGE_URL, EDGE_API_KEY, WIFI_SSID, WIFI_PASSWORD or NODE_ID there.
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

// Every copy of the Wokwi project has the same circuit; NODE_ID (in src/Secrets.h) picks which
// four spaces of the demo parking lot it covers. Only node 1 reports the entrance pass sensors,
// so a vehicle entering is not counted twice. The edge emulator covers the remaining spaces.
#ifndef NODE_ID
#define NODE_ID 1
#endif
static_assert(NODE_ID >= 1 && NODE_ID <= 3, "NODE_ID must be 1, 2 or 3");

constexpr int SPACE_COUNT = 4;
constexpr const char* SPACE_IDS[3][SPACE_COUNT] = {
    {"demo-ss-n1-01", "demo-ss-n1-02", "demo-ss-n1-03", "demo-ss-n1-04"},  // node 1
    {"demo-ss-n1-05", "demo-ss-n1-06", "demo-ss-n1-07", "demo-ss-n1-08"},  // node 2
    {"demo-ss-c1-01", "demo-ss-c1-02", "demo-ss-c1-03", "demo-ss-c1-04"},  // node 3
};
constexpr SpaceConfig SPACES[SPACE_COUNT] = {
    {SPACE_IDS[NODE_ID - 1][0], 13, 34, 16, 4},
    {SPACE_IDS[NODE_ID - 1][1], 14, 35, 17, 5},
    {SPACE_IDS[NODE_ID - 1][2], 27, 32, 18, 23},
    {SPACE_IDS[NODE_ID - 1][3], 26, 33, 19, 25},
};

constexpr PassConfig PASSES[2] = {
    {"demo-ps-01", "IN", 36},   // VP
    {"demo-ps-02", "OUT", 39},  // VN
};
constexpr int PASS_COUNT = NODE_ID == 1 ? 2 : 0;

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
