#include "ButtonController.h"

// ------------------------------------------------------------
// Constructor
// ------------------------------------------------------------

ButtonController::ButtonController(
    uint8_t buttonPin,
    MusicPlayer& musicPlayer
)
    : _buttonPin(buttonPin),
      _musicPlayer(musicPlayer)
{
}


// ------------------------------------------------------------
// Initialization
// ------------------------------------------------------------

void ButtonController::begin()
{
    pinMode(_buttonPin, INPUT_PULLUP);

    _lastReading = digitalRead(_buttonPin);
    _stableState = _lastReading;

    _lastDebounceTime = millis();
}


// ------------------------------------------------------------
// Periodic processing
// ------------------------------------------------------------

void ButtonController::update()
{
    const bool reading = digitalRead(_buttonPin);

    if (reading != _lastReading)
    {
        _lastDebounceTime = millis();
    }

    if (millis() - _lastDebounceTime >= DEBOUNCE_DELAY_MS)
    {
        if (reading != _stableState)
        {
            _stableState = reading;

            // Trigger only when button is pressed.
            if (_stableState == LOW)
            {
                _musicPlayer.nextTrack();
            }
        }
    }

    _lastReading = reading;
}