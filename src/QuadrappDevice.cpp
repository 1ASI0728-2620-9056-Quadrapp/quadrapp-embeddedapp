#include "QuadrappDevice.h"

#include <WiFi.h>
#include <Wire.h>

QuadrappDevice::QuadrappDevice() : display(config::LCD_ADDRESS), edge(EDGE_URL, EDGE_API_KEY) {
    for (int i = 0; i < config::SPACE_COUNT; i++) {
        const auto& space = config::SPACES[i];
        spaceSensors.emplace_back(new UltrasonicSensor(i, space.trigPin, space.echoPin, *this));
        indicators.emplace_back(new SpaceIndicator(space.greenPin, space.redPin));
        distances[i] = -1.0f;
        states[i] = SpaceState::UNKNOWN;
    }
    for (int i = 0; i < config::PASS_COUNT; i++) {
        passSensors.emplace_back(new PassageSensor(i, config::PASSES[i].pin, *this));
    }
}

void QuadrappDevice::begin() {
    Wire.begin(config::LCD_SDA, config::LCD_SCL);
    display.begin();
    display.show(0, "Quadrapp");
    display.show(1, "Iniciando...");
    for (auto& sensor : spaceSensors) sensor->begin();
    for (auto& sensor : passSensors) sensor->begin();
    for (auto& indicator : indicators) indicator->begin();

    passages = xQueueCreate(config::PASS_QUEUE_LENGTH, sizeof(int));
    WiFi.mode(WIFI_STA);
    WiFi.setAutoReconnect(true);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    if (passages == nullptr ||
        xTaskCreatePinnedToCore(networkTask, "edge-network", 12288, this, 1, nullptr, 0) != pdPASS) {
        Serial.println("[node] not enough memory; restarting");
        ESP.restart();
    }
    Serial.printf("[node %d] %d space and %d pass sensors -> %s\n", NODE_ID, config::SPACE_COUNT, config::PASS_COUNT, EDGE_URL);
}

void QuadrappDevice::update() {
    for (auto& sensor : passSensors) sensor->measure();
    if (millis() - lastRangingAt >= config::RANGING_INTERVAL_MS) {
        lastRangingAt = millis();
        spaceSensors[nextSpace]->measure();
        nextSpace = (nextSpace + 1) % config::SPACE_COUNT;
    }
    refreshOutputs();
}

void QuadrappDevice::on(const Event& event) {
    switch (event.id) {
        case UltrasonicSensor::DISTANCE_MEASURED:
            distances[event.source] = spaceSensors[event.source]->distanceCm();
            break;
        case UltrasonicSensor::ECHO_LOST:
            distances[event.source] = -1.0f;
            break;
        case PassageSensor::VEHICLE_PASSED:
            Serial.printf("[node] vehicle %s\n", config::PASSES[event.source].direction);
            if (xQueueSend(passages, &event.source, 0) != pdTRUE) {
                Serial.println("[node] passage queue full: passage lost");
            }
            break;
    }
}

void QuadrappDevice::refreshOutputs() {
    const bool connected = edgeConnected();
    int known = 0;
    int freeSpaces = 0;
    for (int i = 0; i < config::SPACE_COUNT; i++) {
        const SpaceState state = connected ? states[i].load() : SpaceState::UNKNOWN;
        int command = SpaceIndicator::SHOW_UNKNOWN;
        if (state == SpaceState::FREE) {
            command = SpaceIndicator::SHOW_FREE;
            freeSpaces++;
            known++;
        } else if (state == SpaceState::OCCUPIED) {
            command = SpaceIndicator::SHOW_OCCUPIED;
            known++;
        }
        indicators[i]->handle(Command{command});
    }
    display.show(0, known > 0 ? "Libres: " + String(freeSpaces) + "/" + String(known) : String("Libres: --"));
    display.show(1, connected ? "Edge: OK" : WiFi.status() == WL_CONNECTED ? "Edge: sin conex." : "WiFi: conectando");
}

bool QuadrappDevice::edgeConnected() const {
    // Contact first: read after millis(), a newer contact would underflow the subtraction.
    const unsigned long contact = lastContactAt;
    return everConnected && millis() - contact < config::EDGE_LOST_AFTER_MS;
}

void QuadrappDevice::networkTask(void* self) {
    for (;;) {
        static_cast<QuadrappDevice*>(self)->networkCycle();
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}

void QuadrappDevice::networkCycle() {
    if (WiFi.status() != WL_CONNECTED) {
        return;
    }
    deliverPassages();
    deliverSpaces();
    deliverHeartbeats();
}

void QuadrappDevice::deliverPassages() {
    int index;
    while (xQueuePeek(passages, &index, 0) == pdTRUE) {
        const EdgeAnswer answer = edge.sendPass(config::PASSES[index].sensorId, config::PASSES[index].direction);
        registerContact(answer);
        if (answer.delivery == EdgeAnswer::RETRY) {
            return;  // stays first in the queue
        }
        xQueueReceive(passages, &index, 0);
    }
}

void QuadrappDevice::deliverSpaces() {
    if (millis() - lastSampleAt < config::SAMPLE_INTERVAL_MS) {
        return;
    }
    lastSampleAt = millis();
    for (int i = 0; i < config::SPACE_COUNT; i++) {
        const float distance = distances[i];
        if (distance < 0) {
            states[i] = SpaceState::UNKNOWN;
            continue;
        }
        const EdgeAnswer answer = edge.sendSpace(config::SPACES[i].sensorId, distance);
        registerContact(answer);
        if (answer.delivery == EdgeAnswer::RETRY) {
            return;  // edge down: the next sample replaces this one
        }
        states[i] = answer.state;
    }
}

void QuadrappDevice::deliverHeartbeats() {
    if (heartbeatSent && millis() - lastHeartbeatAt < config::HEARTBEAT_INTERVAL_MS) {
        return;
    }
    heartbeatSent = true;
    lastHeartbeatAt = millis();
    for (const auto& space : config::SPACES) {
        if (!deliverHeartbeat(space.sensorId)) return;
    }
    for (const auto& pass : config::PASSES) {
        if (!deliverHeartbeat(pass.sensorId)) return;
    }
}

bool QuadrappDevice::deliverHeartbeat(const char* sensorId) {
    const EdgeAnswer answer = edge.sendHeartbeat(sensorId);
    registerContact(answer);
    return answer.delivery != EdgeAnswer::RETRY;
}

void QuadrappDevice::registerContact(const EdgeAnswer& answer) {
    if (answer.delivery == EdgeAnswer::ACCEPTED) {
        lastContactAt = millis();
        everConnected = true;
    }
}
