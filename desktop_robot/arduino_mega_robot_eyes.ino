// This code is using the Arduino Mega 2650 Board to control the eyes
// Basic random RoboEyes animations


#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <FluxGarage_RoboEyes.h>

#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels

// Declaration for an SSD1306 display connected to I2C (SDA, SCL pins)
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

#define I2C_SDA 20 // A4
#define I2C_SCL 21 // A5

RoboEyes<Adafruit_SSD1306> roboEyes(display);

// Declare and initialize variables
unsigned long lastMoodChange = 0;
int currentMood = 0;

void setup() {
  Serial.begin(115200);

  // Initialize the I2C bus
  Wire.begin(); // Use default I2C pins for Arduino Mega 2560

  // Initialize the display
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { // Address 0x3C for 128x64
    Serial.println(F("SSD1306 allocation failed"));
    for(;;);
  }
  display.display();
  delay(2000); // Pause for 2 seconds

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0,0);
  display.println(F("RoboEyes Test"));
  display.display();
  delay(2000);

  // Initialize RoboEyes
  roboEyes.begin(SCREEN_WIDTH, SCREEN_HEIGHT, 60);
  roboEyes.setAutoblinker(ON, 3, 2);
  roboEyes.setIdleMode(ON, 2, 2);
}

void loop() {
  roboEyes.update();

  if (millis() - lastMoodChange > 4000) {
    lastMoodChange = millis();
    currentMood = (currentMood + 1) % 4;

    if (currentMood == 0) roboEyes.setMood(DEFAULT);
    if (currentMood == 1) roboEyes.setMood(HAPPY);
    if (currentMood == 2) roboEyes.setMood(TIRED);
    if (currentMood == 3) roboEyes.setMood(ANGRY);
  }
}