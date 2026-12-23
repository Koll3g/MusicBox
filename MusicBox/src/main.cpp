#include <Arduino.h>

#include "StatusLed.h"
#include "MusicPlayer.h"
#include "VolumeController.h"

// ------------------------------------------------------------
// Pin configuration
// ------------------------------------------------------------

constexpr uint8_t VOLUME_POT_PIN = A0;


// ------------------------------------------------------------
// Module instances
// ------------------------------------------------------------

StatusLed statusLed;

MusicPlayer musicPlayer(Serial1);

VolumeController volumeController(
    VOLUME_POT_PIN,
    musicPlayer
);


// ------------------------------------------------------------
// Arduino initialization
// ------------------------------------------------------------

void setup()
{
    statusLed.begin();
    musicPlayer.begin();
    volumeController.begin();
}


// ------------------------------------------------------------
// Main processing loop
// ------------------------------------------------------------

void loop()
{
    statusLed.update();
    musicPlayer.update();
    volumeController.update();
}
