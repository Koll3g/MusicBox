#include <Arduino.h>

#include "StatusLed.h"
#include "MusicPlayer.h"
#include "VolumeController.h"
#include "ButtonController.h"

// ------------------------------------------------------------
// Pin configuration
// ------------------------------------------------------------

constexpr uint8_t VOLUME_POT_PIN = A0;
constexpr uint8_t NEXT_BUTTON_PIN = D1;


// ------------------------------------------------------------
// Module instances
// ------------------------------------------------------------

StatusLed statusLed;

MusicPlayer musicPlayer(Serial1);

VolumeController volumeController(
    VOLUME_POT_PIN,
    musicPlayer
);

ButtonController buttonController(
    NEXT_BUTTON_PIN,
    musicPlayer
);

// ------------------------------------------------------------
// Arduino initialization
// ------------------------------------------------------------

void setup()
{
    // Serial.begin(115200);

    // Serial.println("MusicBox starting");

    statusLed.begin();
    musicPlayer.begin();
    volumeController.begin();
    buttonController.begin();

    // Serial.println("Setup completed");
}


// ------------------------------------------------------------
// Main processing loop
// ------------------------------------------------------------

void loop()
{
    statusLed.update();
    musicPlayer.update();
    volumeController.update();
    buttonController.update();

    static unsigned long lastMessage = 0;

    if (millis() - lastMessage >= 2000)
    {
        lastMessage = millis();
        // Serial.println("MusicBox alive");
    }
}