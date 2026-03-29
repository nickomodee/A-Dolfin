#pragma once
#include <Arduino.h>
#include "FS_MX1508.h"

class DCMotor {
    public:
        DCMotor(uint8_t pinA, uint8_t pinB) : _motor(pinA, pinB) {};

        void forwards(uint8_t percentagePower);
        void backwards(uint8_t percentagePower);

        void stop();
        void brake(uint8_t percentagePower = 100);
    
    private:
        MX1508 _motor;
};