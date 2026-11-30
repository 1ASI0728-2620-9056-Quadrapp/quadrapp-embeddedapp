#ifndef QUADRAPP_PASSAGE_SENSOR_H
#define QUADRAPP_PASSAGE_SENSOR_H

#include "NodeCore.h"

/** PIR at one lane of the access: one rising edge is one vehicle. */
class PassageSensor : public Sensor {
public:
    enum EventId { VEHICLE_PASSED = 10 };

    PassageSensor(int index, int pin, EventHandler& handler);
    void begin() override;
    void measure() override;

private:
    const int pin;
    bool active = false;
};

#endif
