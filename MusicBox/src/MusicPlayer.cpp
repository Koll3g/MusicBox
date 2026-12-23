#include "MusicPlayer.h"

// ------------------------------------------------------------
// DFPlayer commands
// ------------------------------------------------------------

namespace
{
    constexpr uint8_t CMD_PLAY_TRACK = 0x03;
    constexpr uint8_t CMD_SET_VOLUME = 0x06;
    constexpr uint8_t CMD_REPEAT_ALL = 0x11;
    constexpr uint8_t CMD_NEXT_TRACK = 0x01;

    constexpr uint16_t DEFAULT_TRACK = 1;
}


// ------------------------------------------------------------
// Constructor
// ------------------------------------------------------------

MusicPlayer::MusicPlayer(HardwareSerial& serial)
    : _serial(serial)
{
}


// ------------------------------------------------------------
// Initialization
// ------------------------------------------------------------

void MusicPlayer::begin()
{
    _serial.begin(BAUD_RATE);

    _startupTime = millis();
    _initialized = false;
}


// ------------------------------------------------------------
// Periodic processing
// ------------------------------------------------------------

void MusicPlayer::update()
{
    if (_initialized)
    {
        return;
    }

    const unsigned long currentTime = millis();

    if (currentTime - _startupTime >= STARTUP_DELAY_MS)
    {
        _initialized = true;

        // Start playback.
        playTrack(DEFAULT_TRACK);

        // Enable continuous playback of all tracks.
        sendCommand(CMD_REPEAT_ALL, 1);
    }
}



// ------------------------------------------------------------
// Playback control
// ------------------------------------------------------------

void MusicPlayer::playTrack(uint16_t trackNumber)
{
    sendCommand(CMD_PLAY_TRACK, trackNumber);
}


// ------------------------------------------------------------
// Volume control
// ------------------------------------------------------------

void MusicPlayer::setVolume(uint8_t volume)
{
    if (volume > 30)
    {
        volume = 30;
    }

    sendCommand(CMD_SET_VOLUME, volume);
}


// ------------------------------------------------------------
// DFPlayer serial protocol
// ------------------------------------------------------------

void MusicPlayer::sendCommand(
    uint8_t command,
    uint16_t parameter
)
{
    const uint8_t version = 0xFF;
    const uint8_t length = 0x06;
    const uint8_t feedback = 0x00;

    const uint8_t parameterHigh = (parameter >> 8) & 0xFF;
    const uint8_t parameterLow = parameter & 0xFF;

    const uint16_t checksum = 0 - (
        version +
        length +
        command +
        feedback +
        parameterHigh +
        parameterLow
    );

    const uint8_t frame[] =
    {
        0x7E,
        version,
        length,
        command,
        feedback,
        parameterHigh,
        parameterLow,
        static_cast<uint8_t>((checksum >> 8) & 0xFF),
        static_cast<uint8_t>(checksum & 0xFF),
        0xEF
    };

    _serial.write(frame, sizeof(frame));
}

// ------------------------------------------------------------
// Next track
// ------------------------------------------------------------

void MusicPlayer::nextTrack()
{
    // Advance to the next track.
    sendCommand(CMD_NEXT_TRACK, 0);

    // Restore repeat-all mode after skipping.
    sendCommand(CMD_REPEAT_ALL, 1);
}