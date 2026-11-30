// OpticalEncoder.cpp
#include <Arduino.h>
#include "OpticalEncoder.h"

OpticalEncoder::OpticalEncoder(int port, OnStateChange onStateChange) : port(port), onStateChange(onStateChange) {}

void OpticalEncoder::setup() {
    pinMode(port, INPUT);
}

OpticalEncoderState OpticalEncoder::getState() {
    return state;
}

void OpticalEncoder::setState(OpticalEncoderState newState) {
    state = newState;
    this->onStateChange(newState);
}
