#include "MotorController.h"

// ------------------------------------------------------------
// Constructor
// ------------------------------------------------------------

MotorController::MotorController(uint8_t pin)
    : _pin(pin)
{
}


// ------------------------------------------------------------
// Initialization
// ------------------------------------------------------------

void MotorController::begin()
{
    pinMode(_pin, OUTPUT);

    // Explicitly configure 8-bit PWM resolution.
    analogWriteResolution(8);

    // Start with motor stopped.
    analogWrite(_pin, 0);

    // Start motor at default speed.
    setSpeed(DEFAULT_SPEED);
}


// ------------------------------------------------------------
// Periodic processing
// ------------------------------------------------------------

void MotorController::update()
{
    // No periodic processing required yet.
}


// ------------------------------------------------------------
// Speed control
// ------------------------------------------------------------

void MotorController::setSpeed(uint8_t speed)
{
    _speed = speed;

    analogWrite(_pin, _speed);
    // digitalWrite(_pin, HIGH);
}


// ------------------------------------------------------------
// Stop motor
// ------------------------------------------------------------

void MotorController::stop()
{
    setSpeed(0);
}