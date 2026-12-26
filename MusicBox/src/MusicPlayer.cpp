#include "MusicPlayer.h"

// ------------------------------------------------------------
// DFPlayer commands
// ------------------------------------------------------------

namespace
{
    constexpr uint8_t CMD_NEXT_TRACK = 0x01;
    constexpr uint8_t CMD_PLAY_TRACK = 0x03;
    constexpr uint8_t CMD_SET_VOLUME = 0x06;
    constexpr uint8_t CMD_REPEAT_ALL = 0x11;
    constexpr uint8_t CMD_QUERY_INIT = 0x3F;

    constexpr uint8_t SD_CARD_AVAILABLE = 0x02;

    constexpr uint8_t DEFAULT_VOLUME = 10;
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

    _ready = false;
    _waitingForResponse = false;

    _lastQueryTime = millis() - QUERY_INTERVAL_MS;
    _rxIndex = 0;
}


// ------------------------------------------------------------
// Periodic processing
// ------------------------------------------------------------

void MusicPlayer::update()
{
    // Process incoming DFPlayer responses.
    processSerial();

    if (_ready)
    {
        return;
    }

    const unsigned long currentTime = millis();

    if (currentTime - _lastQueryTime >= QUERY_INTERVAL_MS)
    {
        _lastQueryTime = currentTime;
        _waitingForResponse = true;

        // Query DFPlayer initialization status.
        sendCommand(CMD_QUERY_INIT, 0);
    }
}


// ------------------------------------------------------------
// Readiness
// ------------------------------------------------------------

bool MusicPlayer::isReady() const
{
    return _ready;
}


// ------------------------------------------------------------
// Process incoming UART data
// ------------------------------------------------------------

void MusicPlayer::processSerial()
{
    while (_serial.available() > 0)
    {
        const uint8_t receivedByte = _serial.read();

        // Wait for start byte.
        if (_rxIndex == 0 && receivedByte != 0x7E)
        {
            continue;
        }

        _rxBuffer[_rxIndex++] = receivedByte;

        if (_rxIndex >= sizeof(_rxBuffer))
        {
            processFrame(_rxBuffer);
            _rxIndex = 0;
        }
    }
}


// ------------------------------------------------------------
// Process DFPlayer response frame
// ------------------------------------------------------------

void MusicPlayer::processFrame(const uint8_t* frame)
{
    // Validate frame structure.
    if (frame[0] != 0x7E ||
        frame[1] != 0xFF ||
        frame[2] != 0x06 ||
        frame[9] != 0xEF)
    {
        return;
    }

    // Validate checksum.
    const uint16_t receivedChecksum =
        (static_cast<uint16_t>(frame[7]) << 8) |
        frame[8];

    const uint16_t calculatedChecksum =
        static_cast<uint16_t>(0 - (
            frame[1] +
            frame[2] +
            frame[3] +
            frame[4] +
            frame[5] +
            frame[6]
        ));

    if (receivedChecksum != calculatedChecksum)
    {
        return;
    }

    // Ignore unrelated responses.
    if (frame[3] != CMD_QUERY_INIT || !_waitingForResponse)
    {
        return;
    }

    _waitingForResponse = false;

    // Initialization response contains available storage flags.
    const uint16_t initializationStatus =
        (static_cast<uint16_t>(frame[5]) << 8) |
        frame[6];

    if ((initializationStatus & SD_CARD_AVAILABLE) == 0)
    {
        return;
    }

    // SD card is available.
    _ready = true;

    // Set a safe initial volume before playback.
    setVolume(DEFAULT_VOLUME);

    // Start playback.
    playTrack(DEFAULT_TRACK);

    // Enable repeat-all AFTER starting playback.
    sendCommand(CMD_REPEAT_ALL, 1);

}


// ------------------------------------------------------------
// Playback control
// ------------------------------------------------------------

void MusicPlayer::playTrack(uint16_t trackNumber)
{
    if (!_ready)
    {
        return;
    }

    sendCommand(CMD_PLAY_TRACK, trackNumber);
}


// ------------------------------------------------------------
// Next track
// ------------------------------------------------------------

void MusicPlayer::nextTrack()
{
    if (!_ready)
    {
        return;
    }

    sendCommand(CMD_NEXT_TRACK, 0);

    // Restore repeat-all mode after skipping.
    sendCommand(CMD_REPEAT_ALL, 1);
}


// ------------------------------------------------------------
// Volume control
// ------------------------------------------------------------

void MusicPlayer::setVolume(uint8_t volume)
{
    if (!_ready)
    {
        return;
    }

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

    const uint16_t checksum = static_cast<uint16_t>(0 - (
        version +
        length +
        command +
        feedback +
        parameterHigh +
        parameterLow
    ));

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