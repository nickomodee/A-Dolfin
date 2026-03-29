#include <Arduino.h>
#include "config.hpp"
#include "LimitSwitch.hpp"
#include "DCMotor.hpp"
#include "ServoMotor.hpp"
#include "RobotArm.hpp"

// left components
LimitSwitch leftSwitchBall{SWITCH_LEFT_BALL_PIN};
LimitSwitch leftSwitchRamp{SWITCH_LEFT_RAMP_PIN};
DCMotor leftMotor{MOTOR_LEFT_PIN_A, MOTOR_LEFT_PIN_B};
ServoMotor leftServo{SERVO_LEFT_PIN};
const ArmConfig leftArmConfig = {
	.fast_pct = FAST_PERCENT,
	.slow_pct = SLOW_PERCENT,
	.forwards_fast_time = LEFT_FORWARDS_FAST_TIME,
	.backwards_fast_time = LEFT_BACKWARDS_FAST_TIME,
	.servo_open_angle = SERVO_OPEN_ANGLE,
	.servo_close_angle = SERVO_CLOSE_ANGLE,
};
RobotArm leftArm{leftSwitchBall, leftSwitchRamp, leftMotor, leftServo, leftArmConfig};

// right components
LimitSwitch rightSwitchBall{SWITCH_RIGHT_BALL_PIN};
LimitSwitch rightSwitchRamp{SWITCH_RIGHT_RAMP_PIN};
DCMotor rightMotor{MOTOR_RIGHT_PIN_A, MOTOR_RIGHT_PIN_B};
ServoMotor rightServo{SERVO_RIGHT_PIN};
const ArmConfig rightArmConfig = {
	.fast_pct = FAST_PERCENT,
	.slow_pct = SLOW_PERCENT,
	.forwards_fast_time = RIGHT_FORWARDS_FAST_TIME,
	.backwards_fast_time = RIGHT_BACKWARDS_FAST_TIME,
	.servo_open_angle = SERVO_OPEN_ANGLE,
	.servo_close_angle = SERVO_CLOSE_ANGLE,
};
RobotArm rightArm{rightSwitchBall, rightSwitchRamp, rightMotor, rightServo, rightArmConfig};

void setup() {
	leftArm.setup();
	rightArm.setup();
}

void loop() {
	leftArm.update();
	rightArm.update();
}