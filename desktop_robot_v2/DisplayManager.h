#ifndef DISPLAY_MANAGER_H
#define DISPLAY_MANAGER_H

#include <Arduino.h>
#include <Adafruit_SSD1306.h>
#include "config.h"

// Assuming RoboEyes library provides a class or functions
// For now, we'll define a simple interface
class DisplayManager {
public:
    DisplayManager();
    bool begin();
    void updateClock(const char* timeStr);
    void updateWeather(float temp, const char* desc);
    void updateMSFT(float price, float change);
    void updateGitHub(int stars, int forks);
    void showMood(int moodId); // 0: Happy, 1: Neutral, 2: Thinking, etc.
    void clear();
    void displayPage(int pageId);

private:
    Adafruit_SSD1306_t *display;
    void drawRoboEyes(int moodId);
};

#endif
