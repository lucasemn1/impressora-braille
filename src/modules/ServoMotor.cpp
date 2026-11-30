//
// Created by Lucas Nóbrega on 28/11/26.
//

#include "ServoMotor.h"
#include <esp32-hal-gpio.h>

ServoMotor::ServoMotor(int enPin, int pin1, int pin2)
    : enPin(enPin), pin1(pin1), pin2(pin2) {}

void ServoMotor::setup() {
    pinMode(enPin, OUTPUT);
    pinMode(pin1, OUTPUT);
    pinMode(pin2, OUTPUT);
}

void ServoMotor::go(MotorState newState) {
    state = newState;
}

void ServoMotor::stop() {
    state = STOP;
}
