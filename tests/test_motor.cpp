#include <Arduino.h>
#include "DCMotor.hpp"
#include "config.hpp"

DCMotor motor{LEFT_MOTOR_PIN_A, LEFT_MOTOR_PIN_B};

void setup() {}

void loop() {
    motor.forwards(MOTOR_FORWARDS_FAST_PERCENT);
    delay(1000);

    motor.forwards(MOTOR_FORWARDS_SLOW_PERCENT);
    delay(1000);
    
    motor.backwards(MOTOR_BACKWARDS_FAST_PERCENT);
    delay(2000);

    motor.backwards(MOTOR_BACKWARDS_SLOW_PERCENT);
    delay(2000);
}