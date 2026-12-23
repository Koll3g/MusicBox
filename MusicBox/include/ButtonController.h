#pragma once

#include <Arduino.h>
#include "MusicPlayer.h"

class ButtonController
{
public:
    ButtonController(uint8_t buttonPin, MusicPlayer& musicPlayer);

    void begin();
    void update();

private:
    uint8_t _buttonPin;
    MusicPlayer& _musicPlayer;

    bool _lastReading = HIGH;
    bool _stableState = HIGH;

    unsigned long _lastDebounceTime = 0;

    static constexpr unsigned long DEBOUNCE_DELAY_MS = 50;
};