# Project Documentation

## 🛠 Implementation Details

The software logic is built around a **State Machine** architecture to ensure the robot remains responsive even while "sleeping" or "thinking."

*   **Non-Blocking Timing:** The code uses `millis()` instead of `delay()`. This allows the ESP8266 to constantly poll the touch sensor for a "Wake Up"
signal while simultaneously tracking the 5-minute timeout.
*   **State Management:** A boolean flag `isAwake` tracks the robot's status.
    *   **Awake State:** The robot cycles through random eye animations every 3 seconds.
    *   **Interaction State:** If the touch sensor is triggered, the robot immediately switches to a "Focused" eye type and resets the 5-minute countdown.
    *   **Sleep State:** After 5 minutes of inactivity, the OLED is cleared and the logic halts until the next touch interaction.
*   **I2C Communication:** Configured specifically for the ESP8266 hardware pins (D2/D1) to communicate with the SSD1306 OLED display.

*   *This project has multiple functions:*
        **WiFi Connectivity**
        **RoboEyes (Separate file)**
        **Weather API Function (Separate file)**
        **Time Function (Separate file)**

## 🚀 How to Use

Follow these steps to deploy the code to your robot:

1.  **Install Libraries:**
    *   Open the Arduino IDE.
    *   Go to **Sketch** -> **Include Library** -> **Manage Libraries**.
    *   Search for and install (if available):
        *   `FluxGarage RoboEyes`
        *   `Adafruit SSD1306`
        *   `Adafruit GFX Library`
        *   `ESP8266WiFi`
        *   `ESP8266HTTPClient`
        *   `WiFiClient`
        *   `ArduinoJson`

2.  **Configure Board:**
    *   Go to **Tools** -> **Board** and select your ESP8266 model. 
        **NodeMCU 1.0 ESP-12E module matches my pin out.**
    *   Ensure the **Port** is correctly selected.

4.  **Copy Code:**
    *   Copy the provided code into a new sketch.

5. **Configure secrets.h: (For separating secrets from ino code)**
    *   ** Only needed if using WiFi or API keys**
    *   In Arduino IDE, in Sketch window, New Sketch Window (CTRL + Shift + N).
    *   Add the following with updates to your SSID, WiFi Password, and Weather API keys:
        *   #ifndef SECRETS_H
        *   #define SECRETS_H
        *   #define SECRET_WIFI_SSID     "YOUR SSID"
        *   #define SECRET_WIFI_PASSWORD "YOUR WIFI PASSWORD"
        *   #define SECRET_OWM_API_KEY   "YOUR API KEY"
        *   #endif

6.  **Upload:**
    *   Click the **Compile** button.
    *   Click the **Upload** button.

5.  **Testing:**
    *   Upon power-up, the eyes will begin random animations.
    *   Tap the touch sensor to see the eyes "focus" and reset the timer.

## 🔌 Wiring Confirmation

Ensure your hardware is connected as follows before powering on the board:

| Component | Pin Name | ESP8266 Pin | Note |
| :--- | :--- | :--- | :--- |
| **OLED Screen** | SDA | **D2 (GPIO4)** | I2C Data |
| **OLED Screen** | SCL | **D1 (GPIO5)** | I2C Clock |
| **OLED Screen** | VCC | **5V / 3.3V** | Check screen specs |
| **OLED Screen** | GND | **GND** | Ground |

**If using a Touch Sensor**
| **Touch Sensor** | I/O | **D5 (GPIO 14)** | Digital Input |
| **Touch Sensor** | VCC | **5V / 3.3V** | Power |
| **Touch Sensor** | GND | **GND** | Ground |

## 📝 Additional Notes

- **Memory Usage:** Ensure that the memory usage does not exceed the available limits. Monitor memory usage during runtime using `Serial.print("Free Heap:
"); Serial.println(ESP.getFreeHeap());`.
- **Optimization:** If you notice that memory usage is still a concern, consider optimizing your code further by reducing the number of global variables and
minimizing the use of large data structures.
- **Library Management:** Ensure that all libraries are up-to-date and compatible with your project.

By following these steps, you should be able to successfully deploy and test your robot.