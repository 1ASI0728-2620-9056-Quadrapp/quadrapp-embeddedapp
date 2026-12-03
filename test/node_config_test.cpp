// Host-side check of the node identities in src/Config.h (no ESP32 needed).
// Run: sh test/run.sh
#include <cstring>
#include "../src/Config.h"

constexpr bool same(const char* a, const char* b) {
    return *a == *b && (*a == '\0' || same(a + 1, b + 1));
}

#ifndef EXPECTED_NODE
#error "compile with -DEXPECTED_NODE=<1|2|3>"
#endif

static_assert(config::SPACE_COUNT == 4, "every node covers four spaces");

#if EXPECTED_NODE == 1
static_assert(same(config::SPACES[0].sensorId, "demo-ss-n1-01"), "node 1 starts at n1-01");
static_assert(same(config::SPACES[3].sensorId, "demo-ss-n1-04"), "node 1 ends at n1-04");
static_assert(config::PASS_COUNT == 2, "node 1 reports the entrance pass sensors");
#elif EXPECTED_NODE == 2
static_assert(same(config::SPACES[0].sensorId, "demo-ss-n1-05"), "node 2 starts at n1-05");
static_assert(same(config::SPACES[3].sensorId, "demo-ss-n1-08"), "node 2 ends at n1-08");
static_assert(config::PASS_COUNT == 0, "only node 1 reports passes, so entries are not counted twice");
#elif EXPECTED_NODE == 3
static_assert(same(config::SPACES[0].sensorId, "demo-ss-c1-01"), "node 3 starts at c1-01");
static_assert(same(config::SPACES[3].sensorId, "demo-ss-c1-04"), "node 3 ends at c1-04");
static_assert(config::PASS_COUNT == 0, "only node 1 reports passes");
#endif

// Pins never change between nodes: every copy of the Wokwi project has the same circuit.
static_assert(config::SPACES[0].trigPin == 13 && config::SPACES[3].echoPin == 33, "same wiring on every node");

int main() { return 0; }
