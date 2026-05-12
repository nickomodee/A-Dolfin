#pragma once
#include <Arduino.h>

class DCMotorPulse {
    public:
        DCMotorPulse::DCMotorPulse(const uint8_t pin) : _pin(pin) {};

        void setup();
        void on();
        void off();
    
    private:
        const uint8_t _pin;
};