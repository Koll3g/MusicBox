#include <Arduino.h>

// ------------------------------------------------------------
// Configuration
// ------------------------------------------------------------

constexpr uint8_t STATUS_LED_PIN = LED_BUILTIN;

constexpr unsigned long LED_BLINK_INTERVAL_MS = 500;


// ------------------------------------------------------------
// Module initialization
// ------------------------------------------------------------

void initializeStatusLed()
{
    pinMode(STATUS_LED_PIN, OUTPUT);

    // XIAO RA4M1 onboard LED is active-low.
    digitalWrite(STATUS_LED_PIN, HIGH);
}


// ------------------------------------------------------------
// Module processing
// ------------------------------------------------------------

void processStatusLed()
{
    static unsigned long lastToggleTime = 0;
    static bool ledEnabled = false;

    const unsigned long currentTime = millis();

    if (currentTime - lastToggleTime >= LED_BLINK_INTERVAL_MS)
    {
        lastToggleTime = currentTime;
        ledEnabled = !ledEnabled;

        digitalWrite(
            STATUS_LED_PIN,
            ledEnabled ? LOW : HIGH
        );
    }
}


// ------------------------------------------------------------
// Arduino entry points
// ------------------------------------------------------------

void setup()
{
    initializeStatusLed();
}

void loop()
{
    processStatusLed();
}