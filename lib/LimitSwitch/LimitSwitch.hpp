#pragma once
#include <Arduino.h>

class LimitSwitch {
    public:
        LimitSwitch(uint8_t pin) :  _pin(pin) {};
        
        void setup();
        // returns true if the switch is pressed
        bool read();
    
    private:
        const uint8_t _pin;
};