#include <Arduino.h>

#include "StatusLed.h"
#include "MusicPlayer.h"
#include "VolumeController.h"
#include "ButtonController.h"
#include "MotorController.h"

// ------------------------------------------------------------
// Pin configuration
// ------------------------------------------------------------

constexpr uint8_t VOLUME_POT_PIN = A0;
constexpr uint8_t NEXT_BUTTON_PIN = D1;
constexpr uint8_t MOTOR_CONTROL_PIN = D5;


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

MotorController motorController(MOTOR_CONTROL_PIN);


// ------------------------------------------------------------
// Arduino initialization
// ------------------------------------------------------------

void setup()
{
    statusLed.begin();
    musicPlayer.begin();
    volumeController.begin();
    buttonController.begin();
    motorController.begin();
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
    motorController.update();
}