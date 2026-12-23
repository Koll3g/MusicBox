#pragma once

#include <Arduino.h>

class MusicPlayer
{
public:
    explicit MusicPlayer(HardwareSerial& serial);

    void begin();
    void update();

    void playTrack(uint16_t trackNumber);
    void nextTrack();
    void setVolume(uint8_t volume);

    bool isReady() const;

private:
    HardwareSerial& _serial;

    bool _ready = false;
    bool _waitingForResponse = false;

    unsigned long _lastQueryTime = 0;

    uint8_t _rxBuffer[10] = {};
    uint8_t _rxIndex = 0;

    static constexpr uint32_t BAUD_RATE = 9600;
    static constexpr unsigned long QUERY_INTERVAL_MS = 250;
    static constexpr uint16_t DEFAULT_TRACK = 1;

    void processSerial();
    void processFrame(const uint8_t* frame);
    void sendCommand(uint8_t command, uint16_t parameter);
};