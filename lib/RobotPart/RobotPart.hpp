#pragma once
#include <Arduino.h>
#include <string.h>

#define DEBUG_PRINTLN(x) Serial.print("["); Serial.print(this->_partName); Serial.print("] "); Serial.println(x);

template<typename StateName>
class RobotPart {
    public:
        RobotPart(StateName state, String partName) : _state(state), _partName(partName) {}
        virtual void setup() = {};
        virtual void update() = 0;
        StateName getState() {
            return _state;
        };
        void setState(StateName newState) {
            // update the stored last time
            _stateStartTime = millis();
            _state = newState;

            _enterState();
        };
        virtual bool hasElapsed(const uint32_t duration) {
            return millis() - _stateStartTime >= duration;
        }
        
    protected:
        virtual void _enterState() = {};

        String _partName;
        StateName _state;
        uint32_t _lastStateTime = 0;
};