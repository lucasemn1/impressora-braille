//
// Created by Lucas Nóbrega on 28/11/26.
//

#include "OpticalEncoder.h"
#include <Arduino.h>
#include "config/PrinterConfig.h"

OpticalEncoder::OpticalEncoder(Pin pin, OnStateChange onStateChange)
    : pin(gpio(pin)), onStateChange(onStateChange), state(BLOCKED), pulses(0), lastChangeUs(0) {}

void OpticalEncoder::setup() {
    pinMode(pin, INPUT);
    state = readPin();
    pulses = 0;
    lastChangeUs = micros();
}

void OpticalEncoder::update() {
    const OpticalEncoderState reading = readPin();
    if (reading == state) return;

    const uint32_t now = micros();
    if (now - lastChangeUs < PrinterConfig::ENCODER_DEBOUNCE_US) return;

    lastChangeUs = now;
    state = reading;

    if (reading == FREE) pulses++;

    if (onStateChange) onStateChange(reading);
}

OpticalEncoderState OpticalEncoder::getState() const {
    return state;
}

uint32_t OpticalEncoder::getPulses() const {
    return pulses;
}

void OpticalEncoder::resetPulses() {
    pulses = 0;
    lastChangeUs = micros();
}

OpticalEncoderState OpticalEncoder::readPin() const {
    return digitalRead(pin) == PrinterConfig::ENCODER_BLOCKED_LEVEL ? BLOCKED : FREE;
}
