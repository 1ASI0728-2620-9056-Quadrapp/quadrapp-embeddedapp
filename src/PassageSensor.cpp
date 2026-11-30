#include "PassageSensor.h"

#include <Arduino.h>

PassageSensor::PassageSensor(int index, int pin, EventHandler& handler) : Sensor(index, handler), pin(pin) {}

void PassageSensor::begin() {
    pinMode(pin, INPUT);
    active = digitalRead(pin) == HIGH;
}

void PassageSensor::measure() {
    const bool now = digitalRead(pin) == HIGH;
    if (now && !active) {
        raise(VEHICLE_PASSED);
    }
    active = now;
}
