#include <WiFi.h>
#include "config.h"
#include "secrets.h"
#include "DataManager.h"
#include "DisplayManager.h"
#include "AudioManager.h"
#include "InputHandler.h"

DataManager dataManager;
DisplayManager displayManager;
AudioManager audioManager;
InputHandler inputHandler;

int currentPage = 0;
int currentMood = 0;
unsigned long lastPageSwitch = 0;

void setup() {
    Serial.begin(115200);

    if (displayManager.begin()) {
        Serial.println("Display initialized");
    }

    if (audioManager.begin()) {
        Serial.println("Audio initialized");
    }

    inputHandler.begin();

    if (dataManager.connectWiFi()) {
        Serial.println("WiFi connected");
    }

    displayManager.clear();
    displayManager.showMood(0);
}

void loop() {
    // Handle Touch Interaction
    if (inputHandler.isPressed()) {
        currentMood = (currentMood + 1) % 4;
        displayManager.showMood(currentMood);
        audioManager.playTone(440, 100);
        lastPageSwitch = millis(); // Reset page timer on touch
    }

    // Page Management Logic
    if (millis() - lastPageSwitch > PAGE_TIMEOUT) {
        currentPage = (currentPage + 1) % 5;
        lastPageSwitch = millis();

        switch (currentPage) {
            case 0:
                displayManager.updateClock("12:00:00");
                break;
            case 1:
                WeatherData data;
                if (dataManager.fetchWeather(data)) {
                    displayManager.updateWeather(data.temp, data.description.c_str());
                }
                break;
            case 2:
                StockData sData;
                if (dataManager.fetchMSFT(sData)) {
                    displayManager.updateMSFT(sData.price, sData.change);
                }
                break;
            case 3:
                GitHubStats gStats;
                if (dataManager.fetchGitHub(gStats)) {
                    displayManager.updateGitHub(gStats.stars, gStats.forks);
                }
                break;
            case 4:
                displayManager.showMood(currentMood); // Show mood page
                break;
        }
    }

    delay(REFRESH_RATE);
}
