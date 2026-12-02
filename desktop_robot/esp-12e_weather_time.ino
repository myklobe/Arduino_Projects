#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClient.h>
#include <ArduinoJson.h>
#include <time.h>
#include "secrets.h"


#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// ESP-12E I2C pins
#define I2C_SDA 4  // GPIO4
#define I2C_SCL 5  // GPIO5

const char* ssid     = SECRET_WIFI_SSID;
const char* password = SECRET_WIFI_PASSWORD;

// OpenWeatherMap
const char* owmHost   = "api.openweathermap.org";
const char* owmApiKey = SECRET_OWM_API_KEY;
const char* owmCity   = "Rosenberg,TX,US";

const unsigned long WEATHER_REFRESH_MS = 60000;  // how often to re-fetch weather
const unsigned long SCREEN_SWITCH_MS   = 5000;   // time <-> weather flip interval

// Houston / US Central time, with automatic daylight saving
const char* TZ_INFO    = "CST6CDT,M3.2.0,M11.1.0";
const char* NTP_SERVER = "pool.ntp.org";

// ---------- Weather data ----------
struct Weather {
  float temp;
  float feelsLike;
  int   humidity;
  String description;
};

int lastHttpCode = 0;  // for on-screen error info

bool fetchWeatherData(Weather &w) {
  WiFiClient client;
  HTTPClient http;

  String url = String("http://") + owmHost +
               "/data/2.5/weather?q=" + owmCity +
               "&units=imperial&appid=" + owmApiKey;

  http.setTimeout(10000);
  http.useHTTP10(true);  // avoids chunked encoding so the stream parses cleanly

  if (!http.begin(client, url)) {
    Serial.println("http.begin failed");
    lastHttpCode = -1;
    return false;
  }

  int code = http.GET();
  lastHttpCode = code;
  Serial.printf("HTTP code: %d\n", code);

  if (code != HTTP_CODE_OK) {
    // Print body for debugging (e.g. 401 invalid API key)
    Serial.println(http.getString());
    http.end();
    return false;
  }

  // Only keep the fields we need so it fits easily in RAM
  JsonDocument filter;
  filter["main"]["temp"]       = true;
  filter["main"]["feels_like"] = true;
  filter["main"]["humidity"]   = true;
  filter["weather"][0]["description"] = true;

  JsonDocument doc;
  DeserializationError err =
      deserializeJson(doc, http.getStream(), DeserializationOption::Filter(filter));
  http.end();

  if (err) {
    Serial.print("JSON parsing failed: ");
    Serial.println(err.c_str());
    return false;
  }

  w.temp        = doc["main"]["temp"] | 0.0f;
  w.feelsLike   = doc["main"]["feels_like"] | 0.0f;
  w.humidity    = doc["main"]["humidity"] | 0;
  w.description = doc["weather"][0]["description"] | "";

  Serial.printf("Temp: %.1fF  Humidity: %d%%  %s\n",
                w.temp, w.humidity, w.description.c_str());
  return true;
}

// ---------- Display ----------
void showWeather(const Weather &w) {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  // Header (size 1)
  display.setTextSize(2);
  display.setCursor(0, 0); //position x, y
  display.print("Rosenberg");

  // Temperature (size 3 -> 24px tall)
  display.setTextSize(3);
  display.setCursor(0, 20); //position x, y 0, 14 default but overlapping
  display.print((int)round(w.temp));
  //display.write(247); // degree symbol (not working)
  display.print("F");

  // Humidity (size 2 -> 16px tall)
  display.setTextSize(2);
  display.setCursor(0, 48); //position x, y
  display.print("Hum ");
  display.print(w.humidity);
  display.print("%");

  display.display();
}

void showMessage(const char* line1, const char* line2 = "");

bool timeIsValid() {
  return time(nullptr) > 1700000000;  // false until NTP has synced
}

void showTime() {
  if (!timeIsValid()) {
    showMessage("Syncing", "time...");
    return;
  }

  time_t now = time(nullptr);
  struct tm t;
  localtime_r(&now, &t);

  int hour12 = t.tm_hour % 12;
  if (hour12 == 0) hour12 = 12;

  char timeBuf[8];
  snprintf(timeBuf, sizeof(timeBuf), "%d:%02d", hour12, t.tm_min);

  char dateBuf[16];
  strftime(dateBuf, sizeof(dateBuf), "%a %b %d", &t);

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  // Day and date on top (size 2)
  display.setTextSize(2);
  display.setCursor(0, 0);
  display.print(dateBuf);

  // Time below (size 3), AM/PM (size 2) beside it
  display.setTextSize(3);
  display.setCursor(0, 34);
  display.print(timeBuf);

  display.setTextSize(2);
  display.setCursor(96, 34);
  display.print(t.tm_hour >= 12 ? "PM" : "AM");

  display.display();
}

void showMessage(const char* line1, const char* line2) {
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println(line1);
  display.println(line2);
  display.display();
}

void showError() {
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("Weather");
  display.println("failed");
  display.setTextSize(1);
  display.print("HTTP code: ");
  display.println(lastHttpCode);
  display.display();
}

// ---------- Arduino ---------
void setup() {
  Serial.begin(115200);
  Wire.begin(I2C_SDA, I2C_SCL);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;);
  }
  display.cp437(true);  // makes write(247) show the degree symbol
  showMessage("Booting...");

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("WiFi connected, IP: ");
  Serial.println(WiFi.localIP());

  showMessage("WiFi", "connected");
  delay(1000);

  // Start NTP with Central time + DST rules
  configTime(TZ_INFO, NTP_SERVER);
  showMessage("Syncing", "time...");
  unsigned long start = millis();
  while (!timeIsValid() && millis() - start < 15000) {
    delay(200);
  }
  Serial.println(timeIsValid() ? "Time synced" : "Time sync timed out (will keep trying)");
}

enum Screen { SCREEN_TIME, SCREEN_WEATHER };

Weather lastWeather;
bool hasWeather = false;
Screen currentScreen = SCREEN_TIME;
unsigned long lastSwitchMs  = 0;
unsigned long lastWeatherMs = 0;
unsigned long lastDrawMs    = 0;
bool needsRedraw = true;
bool firstWeatherTried = false;

void drawCurrentScreen() {
  if (WiFi.status() != WL_CONNECTED && currentScreen == SCREEN_WEATHER && !hasWeather) {
    showMessage("WiFi", "lost");
  } else if (currentScreen == SCREEN_TIME) {
    showTime();
  } else if (hasWeather) {
    showWeather(lastWeather);
  } else {
    showError();
  }
}

void loop() {
  unsigned long now = millis();

  // Refresh weather in the background (immediately at first, then every minute)
  if (WiFi.status() == WL_CONNECTED &&
      (!firstWeatherTried || now - lastWeatherMs >= WEATHER_REFRESH_MS)) {
    firstWeatherTried = true;
    lastWeatherMs = now;
    Weather w;
    if (fetchWeatherData(w)) {
      lastWeather = w;
      hasWeather = true;
    }
    now = millis();  // the fetch can take a while
    needsRedraw = true;
  }

  // Flip screens every 5 seconds
  if (now - lastSwitchMs >= SCREEN_SWITCH_MS) {
    lastSwitchMs = now;
    currentScreen = (currentScreen == SCREEN_TIME) ? SCREEN_WEATHER : SCREEN_TIME;
    needsRedraw = true;
  }

  // Redraw on change, and once a second while the clock is showing
  if (needsRedraw || (currentScreen == SCREEN_TIME && now - lastDrawMs >= 1000)) {
    drawCurrentScreen();
    lastDrawMs = now;
    needsRedraw = false;
  }

  delay(50);
}
