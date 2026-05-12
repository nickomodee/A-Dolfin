#pragma once
#include <Arduino.h>
#include <string.h>
#include "RobotPart.hpp"
#include "DCMotorPulse.hpp"

enum class GuideRailState {
    START,
    DOWN,
    END,
};

class GuideRail : public RobotPart<GuideRailState> {
    public:
        GuideRail(String partName, const uint8_t gate_pin, const uint32_t pulse_time) : RobotPart(GuideRailState::START, partName), _motor(gate_pin), _pulse_time(pulse_time) {};
        void setup() override;
        void update() override;
    
    protected:
        void _enterState() override;
        
    private:
        DCMotorPulse _motor;

        const uint32_t _pulse_time;
};