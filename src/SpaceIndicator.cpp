#include "SpaceIndicator.h"

#include <Arduino.h>

void SpaceIndicator::begin() {
    pinMode(greenPin, OUTPUT);
    pinMode(redPin, OUTPUT);
    handle(Command{SHOW_UNKNOWN});
}

void SpaceIndicator::handle(const Command& command) {
    digitalWrite(greenPin, command.id == SHOW_FREE ? HIGH : LOW);
    digitalWrite(redPin, command.id == SHOW_OCCUPIED ? HIGH : LOW);
}
