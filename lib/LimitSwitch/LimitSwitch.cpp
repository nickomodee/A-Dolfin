#include "LimitSwitch.hpp"

void LimitSwitch::setup() {
    // just use INPUT because we will use a pull-up resistor in the circuit
    pinMode(_pin, INPUT);
}

bool LimitSwitch::read() {
    // active HIGH means the switch is un-pressed because we use a pull-up resistor
    return digitalRead(_pin) == LOW;
}