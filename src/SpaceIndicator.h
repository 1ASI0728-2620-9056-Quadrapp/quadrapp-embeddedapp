#ifndef QUADRAPP_SPACE_INDICATOR_H
#define QUADRAPP_SPACE_INDICATOR_H

#include "NodeCore.h"

/** Green and red LED of a space; both off while its state is unknown. */
class SpaceIndicator : public CommandHandler {
public:
    enum CommandId { SHOW_UNKNOWN = 0, SHOW_FREE = 1, SHOW_OCCUPIED = 2 };

    SpaceIndicator(int greenPin, int redPin) : greenPin(greenPin), redPin(redPin) {}
    void begin();
    void handle(const Command& command) override;

private:
    const int greenPin;
    const int redPin;
};

#endif
