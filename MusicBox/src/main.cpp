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
    statusLed.begin();
    musicPlayer.begin();
    volumeController.begin();
    buttonController.begin();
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
}