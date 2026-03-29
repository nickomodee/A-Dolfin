#include "RobotArm.hpp"

void RobotArm::setup() {
    _switchBall.setup();
    _switchRamp.setup();

    _servo.setup();
}

void RobotArm::update() {
    switch (_state) {
        case ArmState::START:
            // turn on motor
            _motor.forwards(_armConfig.fast_pct);
            _lastTime = millis();
            _state = ArmState::FORWARDS_FAST;
            break;
        
        case ArmState::FORWARDS_FAST:
            // wait until the time has passed or the limit switch has been pressed (but ideally the limit switch should not be pressed until the arm has slowed down)
            if ((millis() - _lastTime >= _armConfig.forwards_fast_time) || (_switchBall.read())) {
                // slow it down
                _motor.forwards(_armConfig.slow_pct);
                _state = ArmState::FORWARDS_SLOW;
            }
            break;
        
        case ArmState::FORWARDS_SLOW:
            if (_switchBall.read()) {
                _motor.brake();
                _state = ArmState::OPEN_GRIPPER;
            }
            break;
        
        case ArmState::OPEN_GRIPPER:
            _servo.setPos(_armConfig.servo_open_angle);

            // turn on motor
            _motor.backwards(_armConfig.fast_pct);
            _lastTime = millis();
            _state = ArmState::BACKWARDS_FAST;
            break;
        
        case ArmState::BACKWARDS_FAST:
            // wait until the time has passed or the limit switch has been pressed (but ideally the limit switch should not be pressed until the arm has slowed down)
            if ((millis() - _lastTime >= _armConfig.backwards_fast_time) || (_switchRamp.read())) {
                // slow it down
                _motor.backwards(_armConfig.slow_pct);
                _state = ArmState::BACKWARDS_SLOW;
            }
            break;
        
        case ArmState::BACKWARDS_SLOW:
            if (_switchRamp.read()) {
                _motor.brake();
                _state = ArmState::CLOSE_GRIPPER;
            }
            break;
        
        case ArmState::CLOSE_GRIPPER:
            _servo.setPos(_armConfig.servo_close_angle);
            _state = ArmState::END;
            break;
        
        case ArmState::END:
            break;
    }
}

ArmState RobotArm::getState() {
    return _state;
}