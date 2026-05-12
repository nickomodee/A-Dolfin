#include "DCMotorPulse.hpp"

void DCMotorPulse::setup() {
    pinMode(_pin, OUTPUT);
}

void DCMotorPulse::on() {
    digitalWrite(_pin, HIGH);
}

void DCMotorPulse::off() {
    digitalWrite(_pin, LOW);
}