/**
 * Quadrapp sensor node (ESP32, simulated in Wokwi): 4 parking spaces and one access.
 */
#include <Arduino.h>

#include "QuadrappDevice.h"

QuadrappDevice* device = nullptr;

void setup() {
    Serial.begin(115200);
    device = new QuadrappDevice();
    device->begin();
}

void loop() {
    device->update();
    delay(10);
}
