#include <Arduino.h>

#include "StatusLed.h"
#include "MusicPlayer.h"

// ------------------------------------------------------------
// Module instances
// ------------------------------------------------------------

StatusLed statusLed;
MusicPlayer musicPlayer(Serial1);


// ------------------------------------------------------------
// Arduino initialization
// ------------------------------------------------------------

void setup()
{
    statusLed.begin();
    musicPlayer.begin();
}


// ------------------------------------------------------------
// Main processing loop
// ------------------------------------------------------------

void loop()
{
    statusLed.update();
    musicPlayer.update();
}