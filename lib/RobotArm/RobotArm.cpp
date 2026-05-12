#include "RobotArm.hpp"

void RobotArm::setup() {
    _switchBall.setup();
    _switchRamp.setup();

    _servo.setup();
}

void RobotArm::update() {
    switch (_state) {
        case ArmState::START:
            DEBUG_PRINTLN("exiting: START");

            // make sure the servo is open at the start
            _servo.setPos(_armConfig.servo_open_angle);
            
            DEBUG_PRINTLN("set state: FORWARDS_FAST");
            setState(ArmState::FORWARDS_FAST);
            break;
        
        case ArmState::FORWARDS_FAST:
            // wait until the time has passed or the limit switch has been pressed
            if (hasElapsed(_armConfig.forwards_fast_time) || _switchBall.read()) {
                DEBUG_PRINTLN("exiting: FORWARDS_FAST");

                if (hasElapsed(_armConfig.forwards_fast_time)) {
                    DEBUG_PRINTLN("reason: timer");
                }
                if (_switchBall.read()) {
                    DEBUG_PRINTLN("reason: ball switch");
                }

                DEBUG_PRINTLN("set state: FORWARDS_SLOW");
                setState(ArmState::FORWARDS_SLOW);
            }
            break;
        
        case ArmState::FORWARDS_SLOW:
            if (_switchBall.read()) {
                DEBUG_PRINTLN("exiting: FORWARDS_SLOW");
                DEBUG_PRINTLN("reason: ball switch");

                // stop the motor
                _motor.brake();

                DEBUG_PRINTLN("set state: CLOSE_GRIPPER");
                setState(ArmState::CLOSE_GRIPPER);
            }
            break;
        
        case ArmState::CLOSE_GRIPPER:        
            if (hasElapsed(_armConfig.servo_close_settle_time)) {
                DEBUG_PRINTLN("exiting: CLOSE_GRIPPER");

                DEBUG_PRINTLN("set state: BACKWARDS_FAST");
                setState(ArmState::BACKWARDS_FAST);
            }
            break;
        
        case ArmState::BACKWARDS_FAST:
            // wait until the time has passed or the limit switch has been pressed
            if (hasElapsed(_armConfig.backwards_fast_time) || _switchRamp.read()) {
                DEBUG_PRINTLN("exiting: BACKWARDS_FAST");

                if (hasElapsed(_armConfig.backwards_fast_time)) {
                    DEBUG_PRINTLN("reason: timer");
                }
                if (_switchRamp.read()) {
                    DEBUG_PRINTLN("reason: ramp switch");
                }

                DEBUG_PRINTLN("set state: BACKWARDS_SLOW");
                setState(ArmState::BACKWARDS_SLOW);
            }
            break;
        
        case ArmState::BACKWARDS_SLOW:
            if (_switchRamp.read()) {
                DEBUG_PRINTLN("exiting: BACKWARDS_SLOW");
                DEBUG_PRINTLN("reason: ramp switch");

                DEBUG_PRINTLN("set state: UPWARDS_FAST");
                setState(ArmState::UPWARDS_FAST);
            }
            break;

        case ArmState::UPWARDS_FAST:
            if (hasElapsed(_armConfig.upwards_fast_time)) {
                DEBUG_PRINTLN("exiting: UPWARDS_FAST");

                // stop the motor
                _motor.brake();

                DEBUG_PRINTLN("set state: OPEN_GRIPPER");
                setState(ArmState::OPEN_GRIPPER);
            }
            break;
        
        case ArmState::OPEN_GRIPPER:
            DEBUG_PRINTLN("state: OPEN_GRIPPER");

            DEBUG_PRINTLN("set state: UPWARDS_FAST");
            setState(ArmState::END);
            break;
        
        case ArmState::END:
            break;
    }
}

void RobotArm::_enterState() {
    switch (_state) {
        case ArmState::START:
            break;

        case ArmState::FORWARDS_FAST:
            _motor.forwards(_armConfig.forwards_fast_pct);
            break;

        case ArmState::FORWARDS_SLOW:
            _motor.forwards(_armConfig.forwards_slow_pct);
            break;

        case ArmState::CLOSE_GRIPPER:
            _servo.setPos(_armConfig.servo_close_angle);
            break;

        case ArmState::BACKWARDS_FAST:
            _motor.backwards(_armConfig.backwards_fast_pct);
            break;

        case ArmState::BACKWARDS_SLOW:
            _motor.backwards(_armConfig.backwards_slow_pct);
            break;
            
        case ArmState::OPEN_GRIPPER:
            _servo.setPos(_armConfig.servo_open_angle);
            break;

        case ArmState::UPWARDS_FAST:
            _motor.forwards(_armConfig.upwards_fast_pct);
            break;
            
        case ArmState::END:
            break;
    }
}