#include <Arduino.h>
#include "config.hpp"
#include "RobotArm.hpp"
#include "GuideRail.hpp"

// left arm
const ArmConfig leftArmConfig = {
	.switch_ball_pin = LEFT_SWITCH_BALL_PIN,
	.switch_ramp_pin = LEFT_SWITCH_RAMP_PIN,
	.motor_pin_a = LEFT_MOTOR_PIN_A,
	.motor_pin_b = LEFT_MOTOR_PIN_B,
	.servo_pin = LEFT_SERVO_PIN,
	.forwards_fast_pct = MOTOR_FORWARDS_FAST_PERCENT,
	.forwards_slow_pct = MOTOR_FORWARDS_SLOW_PERCENT,
	.backwards_fast_pct = MOTOR_BACKWARDS_FAST_PERCENT,
	.backwards_slow_pct = MOTOR_BACKWARDS_SLOW_PERCENT,
	.forwards_fast_time = LEFT_FORWARDS_FAST_TIME,
	.backwards_fast_time = LEFT_BACKWARDS_FAST_TIME,
	.servo_open_angle = SERVO_OPEN_ANGLE,
	.servo_close_angle = SERVO_CLOSE_ANGLE,
	.servo_close_settle_time = SERVO_CLOSE_SETTLE_TIME,
};
RobotArm leftArm{"LEFT", leftArmConfig};

// right arm
const ArmConfig rightArmConfig = {
	.switch_ball_pin = RIGHT_SWITCH_BALL_PIN,
	.switch_ramp_pin = RIGHT_SWITCH_RAMP_PIN,
	.motor_pin_a = RIGHT_MOTOR_PIN_A,
	.motor_pin_b = RIGHT_MOTOR_PIN_B,
	.servo_pin = RIGHT_SERVO_PIN,
	.forwards_fast_pct = MOTOR_FORWARDS_FAST_PERCENT,
	.forwards_slow_pct = MOTOR_FORWARDS_SLOW_PERCENT,
	.backwards_fast_pct = MOTOR_BACKWARDS_FAST_PERCENT,
	.backwards_slow_pct = MOTOR_BACKWARDS_SLOW_PERCENT,
	.forwards_fast_time = RIGHT_FORWARDS_FAST_TIME,
	.backwards_fast_time = RIGHT_BACKWARDS_FAST_TIME,
	.servo_open_angle = SERVO_OPEN_ANGLE,
	.servo_close_angle = SERVO_CLOSE_ANGLE,
	.servo_close_settle_time = SERVO_CLOSE_SETTLE_TIME,
};
RobotArm rightArm{"RIGHT", rightArmConfig};

// guide rail
GuideRail guideRail{"GUIDE", GUIDE_GATE_PIN, GUIDE_PULSE_TIME};

void setup() {
	Serial.begin(9600);

	leftArm.setup();
	rightArm.setup();
	guideRail.setup();
}

void loop() {
	leftArm.update();
	// right arm waits at BACKWARDS_SLOW until left is rising
    if (rightArm.getState() != ArmState::CLOSE_GRIPPER || leftArm.getState() >= ArmState::UPWARDS_FAST) {
        rightArm.update();
    }
	guideRail.update();
}