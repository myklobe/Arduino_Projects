#ifndef AUDIO_MANAGER_H
#define AUDIO_MANAGER_H

#include <Arduino.h>
#include <driver/i2s.h>
#include "config.h"

class AudioManager {
public:
    AudioManager();
    bool begin();
    void playTone(int freq, int duration);
    void recordMic(); // Placeholder for recording logic

private:
    void setupI2S();
};

#endif
