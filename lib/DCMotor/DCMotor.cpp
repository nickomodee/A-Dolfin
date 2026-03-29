#include "DCMotor.hpp"

void DCMotor::forwards(uint8_t percentagePower) {
    _motor.motorGoP(percentagePower);
}

void DCMotor::backwards(uint8_t percentagePower) {
    _motor.motorGoP(-percentagePower);
}

void DCMotor::stop() {
    _motor.motorStop();
}

void DCMotor::brake(uint8_t percentagePower) {
    _motor.motorBrake(percentagePower);
}