#include "StatusLed.h"

// ------------------------------------------------------------
// Constructor
// ------------------------------------------------------------

StatusLed::StatusLed(
    uint8_t pin,
    unsigned long blinkIntervalMs
)
    : _pin(pin),
      _blinkIntervalMs(blinkIntervalMs)
{
}


// ------------------------------------------------------------
// Initialization
// ------------------------------------------------------------

void StatusLed::begin()
{
    pinMode(_pin, OUTPUT);

    _isEnabled = false;
    _lastToggleTime = millis();

    setEnabled(false);
}


// ------------------------------------------------------------
// Periodic processing
// ------------------------------------------------------------

void StatusLed::update()
{
    const unsigned long currentTime = millis();

    if (currentTime - _lastToggleTime >= _blinkIntervalMs)
    {
        _lastToggleTime = currentTime;

        _isEnabled = !_isEnabled;

        setEnabled(_isEnabled);
    }
}


// ------------------------------------------------------------
// Hardware control
// ------------------------------------------------------------

void StatusLed::setEnabled(bool enabled)
{
    // XIAO RA4M1 onboard LED is active-low.
    digitalWrite(_pin, enabled ? LOW : HIGH);
}