#include "StatusDisplay.h"

void StatusDisplay::begin() {
    lcd.init();
    lcd.backlight();
}

void StatusDisplay::show(int row, String text) {
    text = text.substring(0, 16);
    while (text.length() < 16) {
        text += ' ';
    }
    if (rows[row] == text) {
        return;
    }
    rows[row] = text;
    lcd.setCursor(0, row);
    lcd.print(text);
}
