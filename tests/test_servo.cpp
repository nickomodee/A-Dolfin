#include <Arduino.h>
#include "ServoMotor.hpp"
#include "config.hpp"

ServoMotor servo{LEFT_SERVO_PIN};

void setup() {
    servo.setup();
}

void loop() {
    servo.setPos(SERVO_CLOSE_ANGLE);
    delay(2000);

    servo.setPos(SERVO_OPEN_ANGLE);
    delay(1000);
}