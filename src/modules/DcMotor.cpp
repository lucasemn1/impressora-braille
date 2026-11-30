//
//
// Created by Lucas Nóbrega on 28/11/26.
//

#include "DcMotor.h"
#include <Arduino.h>

DcMotor::DcMotor(int enaPin, int in1Pin, int in2Pin)
    : enaPin(enaPin), in1Pin(in1Pin), in2Pin(in2Pin), state(STOP) {}

void DcMotor::setup() {
    pinMode(enaPin, OUTPUT);
    pinMode(in1Pin, OUTPUT);
    pinMode(in2Pin, OUTPUT);
    stop();
}

MotorState DcMotor::getState() {
    return state;
}

void DcMotor::start(MotorState newState) {
    if (newState == CW) {
        digitalWrite(in1Pin, HIGH);
        digitalWrite(in2Pin, LOW);
        analogWrite(enaPin, 255);
        state = CW;
    } else if (newState == MotorState::CCW) {
        digitalWrite(in1Pin, LOW);
        digitalWrite(in2Pin, HIGH);
        analogWrite(enaPin, 255);
        state = CCW;
    } else {
        stop();
    }
}

void DcMotor::stop() {
    digitalWrite(in1Pin, LOW);
    digitalWrite(in2Pin, LOW);
    analogWrite(enaPin, LOW);
    state = STOP;
}