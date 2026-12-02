#ifndef INPUT_HANDLER_H
#define INPUT_HANDLER_H

#include <Arduino.h>
#include "config.h"

class InputHandler {
public:
    InputHandler();
    bool begin();
    bool isPressed();
    int getLastTouch();

private:
    int lastTouch;
};

#endif
