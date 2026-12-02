#include "InputHandler.h"

InputHandler::InputHandler() : lastTouch(0) {}

bool InputHandler::begin() {
    pinMode(TOUCH_PIN, INPUT);
    return true;
}

bool InputHandler::isPressed() {
    if (digitalRead(TOUCH_PIN) == HIGH) {
        lastTouch = millis();
        return true;
    }
    return false;
}

int InputHandler::getLastTouch() {
    return lastTouch;
}
