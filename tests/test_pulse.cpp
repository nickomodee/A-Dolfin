#include <Arduino.h>
#include "config.hpp"
#include "DCMotorPulse.hpp"

DCMotorPulse tranny{GUIDE_GATE_PIN};

void setup() {
    tranny.setup();
}

void loop() {
    tranny.on();
    delay(500);

    tranny.off();
    delay(500);
}