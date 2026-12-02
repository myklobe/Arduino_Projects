#include "DisplayManager.h"
#include <Adafruit_GFX.h>

DisplayManager::DisplayManager() {
    // Initialize display pointer
}

bool DisplayManager::begin() {
    display = new Adafruit_SSD1306_t();
    if (display->begin(SSD1306_SWITCHCAPVCC, OLED_SDA, OLED_SCL, &Wire)) {
        display->clearDisplay();
        display->display();
        return true;
    }
    return false;
}

void DisplayManager::clear() {
    display->clearDisplay();
    display->display();
}

void DisplayManager::drawRoboEyes(int moodId) {
    // Placeholder for RoboEyes logic
    // We will integrate the actual library here
    display->clearDisplay();
    display->setTextSize(1);
    display->setTextColor(SSD1306_WHITE);
    display->setCursor(0, 0);
    display->println("RoboEyes Mood:");
    display->println(moodId == 0 ? "Happy" : (moodId == 1 ? "Neutral" : "Thinking"));
    display->display();
}

void DisplayManager::showMood(int moodId) {
    drawRoboEyes(moodId);
}

void DisplayManager::updateClock(const char* timeStr) {
    display->clearDisplay();
    display->setCursor(0, 0);
    display->println("Clock:");
    display->println(timeStr);
    display->display();
}

void DisplayManager::updateWeather(float temp, const char* desc) {
    display->clearDisplay();
    display->setCursor(0, 0);
    display->printf("Temp: %.1fC\n", temp);
    display->printf("Desc: %s\n", desc);
    display->display();
}

void DisplayManager::updateMSFT(float price, float change) {
    display->clearDisplay();
    display->setCursor(0, 0);
    display->printf("MSFT: $%.2f\n", price);
    display->printf("Chg: %.2f\n", change);
    display->display();
}

void DisplayManager::updateGitHub(int stars, int forks) {
    display->clearDisplay();
    display->setCursor(0, 0);
    display->printf("Stars: %d\n", stars);
    display->printf("Forks: %d\n", forks);
    display->display();
}

void DisplayManager::displayPage(int pageId) {
    // Page logic
}
