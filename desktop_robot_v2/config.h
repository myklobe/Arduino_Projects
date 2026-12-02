#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// --- Hardware Pin Definitions ---
// These are common defaults for the ESP32-S3-Cam
// Adjust these if your wiring differs.

// OLED (I2C)
#define OLED_SDA 8
#define OLED_SCL 9

// I2S (Audio)
// NS4168 Amp & INMP441 Mic
#define I2S_SCK 12
#define I2S_WS  13
#define I2S_SD  14

// Touch Button (TTP223)
#define TOUCH_PIN 15

// --- Display Settings ---
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// --- System Settings ---
#define PAGE_TIMEOUT 10000 // 10 seconds to switch page automatically
#define REFRESH_RATE 50     // ms

#endif
