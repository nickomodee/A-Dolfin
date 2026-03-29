#pragma once
#include <Arduino.h>
#include "LimitSwitch.hpp"
#include "DCMotor.hpp"
#include "ServoMotor.hpp"

enum class ArmState {
    START,
    FORWARDS_FAST,
    FORWARDS_SLOW,
    CLOSE_GRIPPER,
    BACKWARDS_FAST,
    BACKWARDS_SLOW,
    OPEN_GRIPPER,
    END,
};

struct ArmConfig {
    uint8_t fast_pct;
    uint8_t slow_pct;
    uint32_t forwards_fast_time; // milliseconds
    uint32_t backwards_fast_time; // milliseconds
    uint8_t servo_open_angle;
    uint8_t servo_close_angle;
};

class RobotArm {
    public:
        RobotArm(LimitSwitch& switchBall, LimitSwitch& switchRamp, DCMotor& motor, ServoMotor& servo, const ArmConfig& armConfig)
            : _switchBall(switchBall), _switchRamp(switchRamp), _motor(motor), _servo(servo), _armConfig(armConfig) {}

        void setup();
        void update();
        ArmState getState();

    private:
        LimitSwitch& _switchBall;
        LimitSwitch& _switchRamp;

        DCMotor& _motor;
        ServoMotor& _servo;

        ArmConfig _armConfig;
        ArmState _state = ArmState::START;
        uint32_t _lastTime = 0;
};