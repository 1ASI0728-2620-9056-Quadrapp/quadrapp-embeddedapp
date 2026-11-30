#ifndef QUADRAPP_ULTRASONIC_SENSOR_H
#define QUADRAPP_ULTRASONIC_SENSOR_H

#include "NodeCore.h"

/** HC-SR04 over a parking space. It only measures: the edge decides FREE or OCCUPIED. */
class UltrasonicSensor : public Sensor {
public:
    enum EventId { DISTANCE_MEASURED = 1, ECHO_LOST = 2 };

    UltrasonicSensor(int index, int trigPin, int echoPin, EventHandler& handler);
    void begin() override;
    void measure() override;
    float distanceCm() const { return lastDistanceCm; }

private:
    const int trigPin;
    const int echoPin;
    float lastDistanceCm = 0;
};

#endif
