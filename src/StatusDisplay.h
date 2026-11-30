#ifndef QUADRAPP_STATUS_DISPLAY_H
#define QUADRAPP_STATUS_DISPLAY_H

#include <Arduino.h>
#include <LiquidCrystal_I2C.h>

/** LCD 16x2; writes a row only when its text changes. */
class StatusDisplay {
public:
    explicit StatusDisplay(int address) : lcd(address, 16, 2) {}
    void begin();
    void show(int row, String text);

private:
    LiquidCrystal_I2C lcd;
    String rows[2];
};

#endif
