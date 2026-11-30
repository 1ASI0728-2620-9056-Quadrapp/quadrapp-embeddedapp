#ifndef QUADRAPP_DEVICE_H
#define QUADRAPP_DEVICE_H

#include <Arduino.h>

#include <atomic>
#include <memory>
#include <vector>

#include "Config.h"
#include "EdgeClient.h"
#include "NodeCore.h"
#include "PassageSensor.h"
#include "SpaceIndicator.h"
#include "StatusDisplay.h"
#include "UltrasonicSensor.h"

/**
 * The sensor node. update() (main loop) reads the sensors and drives the LEDs and the LCD; a
 * network task talks to the edge, so a slow edge never makes the node miss a vehicle.
 * Both share only atomics and a FreeRTOS queue.
 */
class QuadrappDevice : public EventHandler {
public:
    QuadrappDevice();
    void begin();
    void update();
    void on(const Event& event) override;

private:
    static void networkTask(void* self);
    void networkCycle();
    void deliverPassages();
    void deliverSpaces();
    void deliverHeartbeats();
    bool deliverHeartbeat(const char* sensorId);
    void registerContact(const EdgeAnswer& answer);
    bool edgeConnected() const;
    void refreshOutputs();

    std::vector<std::unique_ptr<UltrasonicSensor>> spaceSensors;
    std::vector<std::unique_ptr<PassageSensor>> passSensors;
    std::vector<std::unique_ptr<SpaceIndicator>> indicators;
    StatusDisplay display;
    EdgeClient edge;  // network task only

    std::atomic<float> distances[config::SPACE_COUNT];  // negative: no valid measurement
    std::atomic<SpaceState> states[config::SPACE_COUNT];
    std::atomic<unsigned long> lastContactAt{0};
    std::atomic<bool> everConnected{false};
    QueueHandle_t passages = nullptr;  // indexes of config::PASSES

    int nextSpace = 0;
    unsigned long lastRangingAt = 0;
    unsigned long lastSampleAt = 0;     // network task only
    unsigned long lastHeartbeatAt = 0;  // network task only
    bool heartbeatSent = false;         // network task only
};

#endif
