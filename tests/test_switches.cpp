#include <Arduino.h>
#include "LimitSwitch.hpp"
#include "config.hpp"

LimitSwitch switchA{LEFT_SWITCH_BALL_PIN};
LimitSwitch switchB{LEFT_SWITCH_RAMP_PIN};
LimitSwitch switchC{RIGHT_SWITCH_BALL_PIN};
LimitSwitch switchD{RIGHT_SWITCH_RAMP_PIN};

void setup() {
    Serial.begin(9600);
    switchA.setup();
    switchB.setup();
    switchC.setup();
    switchD.setup();
}

void loop() {
    if (switchA.read()) {
        Serial.println("Switch A pressed");
    }
    
    if (switchB.read()) {
        Serial.println("Switch B pressed");
    }
    
    // if (switchC.read()) {
    //     Serial.println("Switch C pressed");
    // }
    
    // if (switchD.read()) {
    //     Serial.println("Switch D pressed");
    // }

    delay(100);
}