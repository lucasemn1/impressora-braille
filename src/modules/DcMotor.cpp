//
// Created by Lucas Nóbrega on 28/11/26.
//

#include "DcMotor.h"
#include <Arduino.h>

DcMotor::DcMotor(Pin enaPin, Pin in1Pin, Pin in2Pin)
    : enaPin(gpio(enaPin)), in1Pin(gpio(in1Pin)), in2Pin(gpio(in2Pin)), state(STOP) {}

void DcMotor::setup() {
    pinMode(enaPin, OUTPUT);
    pinMode(in1Pin, OUTPUT);
    pinMode(in2Pin, OUTPUT);
    stop();
}

MotorState DcMotor::getState() const {
    return state;
}

void DcMotor::start(MotorState newState, uint8_t speed) {
    if (newState == CW) {
        digitalWrite(in1Pin, HIGH);
        digitalWrite(in2Pin, LOW);
    } else if (newState == CCW) {
        digitalWrite(in1Pin, LOW);
        digitalWrite(in2Pin, HIGH);
    } else {
        stop();
        return;
    }

    analogWrite(enaPin, speed);
    state = newState;
}

void DcMotor::brake() {
    digitalWrite(in1Pin, HIGH);
    digitalWrite(in2Pin, HIGH);
    analogWrite(enaPin, 255);
    state = STOP;
}

void DcMotor::stop() {
    digitalWrite(in1Pin, LOW);
    digitalWrite(in2Pin, LOW);
    analogWrite(enaPin, 0);
    state = STOP;
}
