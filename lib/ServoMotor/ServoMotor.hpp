#pragma once
#include "Servo.h"

class ServoMotor {
    public:
        ServoMotor(uint8_t pin) : _pin(pin) {};

        void setup();
        void setPos(uint8_t angle);
    
    private:
        const uint8_t _pin;
        Servo _servo;
};