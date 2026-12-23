#pragma once

#include <Arduino.h>
#include "MusicPlayer.h"

class VolumeController
{
public:
    VolumeController(uint8_t analogPin, MusicPlayer& musicPlayer);

    void begin();
    void update();

private:
    uint8_t _analogPin;
    MusicPlayer& _musicPlayer;

    int _lastVolume = -1;
    unsigned long _lastUpdateTime = 0;

    static constexpr unsigned long UPDATE_INTERVAL_MS = 100;
    static constexpr uint8_t MAX_VOLUME = 30;

    uint8_t readVolume();
};