#pragma once

#include <Arduino.h>

class MotorController
{
public:
    explicit MotorController(uint8_t pin);

    void begin();
    void update();

    void setSpeed(uint8_t speed);
    void stop();

private:
    uint8_t _pin;
    uint8_t _speed = 191;

    static constexpr uint8_t DEFAULT_SPEED = 255;
};