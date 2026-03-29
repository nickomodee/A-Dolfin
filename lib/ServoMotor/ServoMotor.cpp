#include "ServoMotor.hpp"

void ServoMotor::setup() {
    _servo.attach(_pin);
}

void ServoMotor::setPos(uint8_t angle) {
    _servo.write(angle);
}