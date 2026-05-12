#include <Arduino.h>
#include "config.hpp"
#include "GuideRail.hpp"

GuideRail guideRail{"GUIDE", GUIDE_GATE_PIN, GUIDE_PULSE_TIME};

void setup() {
    guideRail.setup();
}

void loop() {
    Serial.begin(9600);
    
    guideRail.update();
}