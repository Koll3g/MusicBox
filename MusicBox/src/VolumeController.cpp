#include "VolumeController.h"

// ------------------------------------------------------------
// Constructor
// ------------------------------------------------------------

VolumeController::VolumeController(
    uint8_t analogPin,
    MusicPlayer& musicPlayer
)
    : _analogPin(analogPin),
      _musicPlayer(musicPlayer)
{
}


// ------------------------------------------------------------
// Initialization
// ------------------------------------------------------------

void VolumeController::begin()
{
    pinMode(_analogPin, INPUT);

    _lastVolume = -1;
    _lastUpdateTime = millis();
}


// ------------------------------------------------------------
// Periodic processing
// ------------------------------------------------------------

void VolumeController::update()
{
    // Wait until the DFPlayer is ready.
    if (!_musicPlayer.isReady())
    {
        return;
    }

    const unsigned long currentTime = millis();

    if (currentTime - _lastUpdateTime < UPDATE_INTERVAL_MS)
    {
        return;
    }

    _lastUpdateTime = currentTime;

    const uint8_t volume = readVolume();

    if (volume != _lastVolume)
    {
        _lastVolume = volume;
        _musicPlayer.setVolume(volume);
    }
}


// ------------------------------------------------------------
// Volume calculation
// ------------------------------------------------------------

uint8_t VolumeController::readVolume()
{
    // Default Arduino ADC resolution: 10-bit (0-1023).
    const int analogValue = analogRead(_analogPin);

    // Convert potentiometer position to DFPlayer volume (0-30).
    const long volume = map(
        analogValue,
        0,
        1023,
        0,
        MAX_VOLUME
    );

    return static_cast<uint8_t>(
        constrain(volume, 0L, static_cast<long>(MAX_VOLUME))
    );
}