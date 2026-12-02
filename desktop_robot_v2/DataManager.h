#ifndef DATA_MANAGER_H
#define DATA_MANAGER_H

#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include "secrets.h"
#include "config.h"

struct WeatherData {
    float temp;
    float humidity;
    String description;
    String moonPhase;
};

struct StockData {
    float price;
    float change;
};

struct GitHubStats {
    int stars;
    int forks;
    int followers;
};

class DataManager {
public:
    DataManager();
    bool connectWiFi();
    bool fetchWeather(WeatherData &data);
    bool fetchMSFT(StockData &data);
    bool fetchGitHub(GitHubStats &data);

private:
    String getCity = "Rosenberg"; // Default, can be made configurable
};

#endif
