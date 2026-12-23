#pragma once

#include <Arduino.h>

class MusicPlayer
{
public:
    explicit MusicPlayer(HardwareSerial& serial);

    void begin();
    void update();

    void playTrack(uint16_t trackNumber);
    void setVolume(uint8_t volume);
    void nextTrack();

private:
    HardwareSerial& _serial;

    bool _initialized = false;
    unsigned long _startupTime = 0;

    static constexpr unsigned long STARTUP_DELAY_MS = 3000;
    static constexpr uint32_t BAUD_RATE = 9600;

    void sendCommand(uint8_t command, uint16_t parameter);
};