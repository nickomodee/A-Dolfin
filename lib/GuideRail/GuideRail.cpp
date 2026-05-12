#include "GuideRail.hpp"

void GuideRail::setup() {
    _motor.setup();
}

void GuideRail::update() {
    switch (_state) {
        case GuideRailState::START:
            DEBUG_PRINTLN("exiting: START");

            DEBUG_PRINTLN("set state: DOWN");
            setState(GuideRailState::DOWN);
            break;
        
        case GuideRailState::DOWN:
            if (hasElapsed(_pulse_time)) {
                DEBUG_PRINTLN("exiting: DOWN");
                DEBUG_PRINTLN("reason: timer");

                // stop the motor
                _motor.off();

                DEBUG_PRINTLN("set state: END");
                setState(GuideRailState::END);
            }
            break;
        
        case GuideRailState::END:
            break;
    }
}

void GuideRail::_enterState() {
    switch (_state) {
        case GuideRailState::START:
            break;

        case GuideRailState::DOWN:
            _motor.on();
            break;
        
        case GuideRailState::END:
            break;
    }
}