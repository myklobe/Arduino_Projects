#include "DataManager.h"

DataManager::DataManager() {}

bool DataManager::connectWiFi() {
    WiFi.begin(WIFI_SSID, WIFI_PASS);
    Serial.print("Connecting to WiFi");
    while (WiFi.status() != WL_CONNECTED) {
        Serial.print(".");
        delay(500);
    }
    Serial.println("\nConnected!");
    return true;
}

bool DataManager::fetchWeather(WeatherData &data) {
    if (WiFi.status() != WL_CONNECTED) return false;

    HTTPClient http;
    String url = "http://api.openweathermap.org/data/2.5/weather?q=" + getCity + "&appid=" + String(OPENWEATHERMAP_KEY);

    http.begin(url);
    int httpCode = http.GET();

    if (httpCode == HTTP_CODE_OK) {
        String payload = http.getString();
        StaticJsonDocument<1024> doc;
        deserializeJson(doc, payload);

        data.temp = doc["main"]["temp"];
        data.humidity = doc["main"]["humidity"];
        data.description = doc["weather"][0]["description"].as<String>();
        // Moon phase usually comes from a different endpoint, but we'll check if it's in the payload
        // If not, we'll handle it in a separate call if needed

        http.end();
        return true;
    }
    http.end();
    return false;
}

bool DataManager::fetchMSFT(StockData &data) {
    if (WiFi.status() != WL_CONNECTED) return false;

    HTTPClient http;
    // Placeholder for a stock API (e.g., Alpha Vantage or Finnhub)
    String url = "https://api.example.com/stock/MSFT?apikey=" + String(MSFT_STOCK_API_KEY);

    http.begin(url);
    int httpCode = http.GET();

    if (httpCode == HTTP_CODE_OK) {
        String payload = http.getString();
        StaticJsonDocument<512> doc;
        deserializeJson(doc, payload);

        data.price = doc["price"].as<float>();
        data.change = doc["change"].as<float>();

        http.end();
        return true;
    }
    http.end();
    return false;
}

bool DataManager::fetchGitHub(GitHubStats &data) {
    if (WiFi.status() != WL_CONNECTED) return false;

    HTTPClient http;
    String url = "https://api.github.com/users/" + String(GITHUB_USERNAME);

    http.begin(url);
    int httpCode = http.GET();

    if (httpCode == HTTP_CODE_OK) {
        String payload = http.getString();
        StaticJsonDocument<1024> doc;
        deserializeJson(doc, payload);

        data.stars = doc["stargazers_count"];
        data.forks = doc["forks_count"];
        data.followers = doc["followers"];

        http.end();
        return true;
    }
    http.end();
    return false;
}
