#pragma once

#include <Arduino.h>

class StatusLed
{
public:
    explicit StatusLed(
        uint8_t pin = LED_BUILTIN,
        unsigned long blinkIntervalMs = 500
    );

    void begin();
    void update();

private:
    uint8_t _pin;
    unsigned long _blinkIntervalMs;

    unsigned long _lastToggleTime = 0;
    bool _isEnabled = false;

    void setEnabled(bool enabled);
};