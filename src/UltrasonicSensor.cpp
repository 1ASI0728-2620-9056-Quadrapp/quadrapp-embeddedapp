#include "UltrasonicSensor.h"

#include <Arduino.h>

namespace {
constexpr float MIN_CM = 2.0f;
constexpr float MAX_CM = 400.0f;
constexpr float TOLERANCE_CM = 10.0f;  // measuring error at the end of the range
constexpr unsigned long ECHO_TIMEOUT_US = 30000;
}  // namespace

UltrasonicSensor::UltrasonicSensor(int index, int trigPin, int echoPin, EventHandler& handler)
    : Sensor(index, handler), trigPin(trigPin), echoPin(echoPin) {}

void UltrasonicSensor::begin() {
    pinMode(trigPin, OUTPUT);
    digitalWrite(trigPin, LOW);
    pinMode(echoPin, INPUT);
}

void UltrasonicSensor::measure() {
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    const unsigned long pulseUs = pulseIn(echoPin, HIGH, ECHO_TIMEOUT_US);
    const float distance = pulseUs / 58.0f;
    // No echo is a failed measurement, not a free space.
    if (pulseUs == 0 || distance > MAX_CM + TOLERANCE_CM) {
        raise(ECHO_LOST);
        return;
    }
    lastDistanceCm = constrain(distance, MIN_CM, MAX_CM);  // the edge only accepts 2-400
    raise(DISTANCE_MEASURED);
}
