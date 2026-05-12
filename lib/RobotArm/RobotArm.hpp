#pragma once
#include <Arduino.h>
#include <string.h>
#include "RobotPart.hpp"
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
    UPWARDS_FAST,
    OPEN_GRIPPER,
    END,
};

struct ArmConfig {
    // pins
    uint8_t switch_ball_pin;
    uint8_t switch_ramp_pin;
    uint8_t motor_pin_a;
    uint8_t motor_pin_b;
    uint8_t servo_pin;
    // behaviour
    uint8_t forwards_fast_pct;
    uint8_t forwards_slow_pct;
    uint8_t backwards_fast_pct;
    uint8_t backwards_slow_pct;
    uint8_t upwards_fast_pct;
    uint32_t forwards_fast_time; // milliseconds
    uint32_t backwards_fast_time; // milliseconds
    uint32_t upwards_fast_time; // milliseconds
    uint8_t servo_open_angle;
    uint8_t servo_close_angle;
    uint32_t servo_close_settle_time; // milliseconds
};

class RobotArm : public RobotPart<ArmState> {
    public:
        RobotArm(String partName, const ArmConfig& armConfig)
            : RobotPart(ArmState::START, partName), _switchBall(armConfig.switch_ball_pin), _switchRamp(armConfig.switch_ramp_pin), _motor(armConfig.motor_pin_a, armConfig.motor_pin_b), _servo(armConfig.servo_pin), _armConfig(armConfig) {}

        void setup() override;
        void update() override;

    protected:
        void _enterState() override;

    private:
        LimitSwitch _switchBall;
        LimitSwitch _switchRamp;

        DCMotor _motor;
        ServoMotor _servo;

        ArmConfig _armConfig;
};