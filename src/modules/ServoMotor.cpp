//
// Created by Lucas Nóbrega on 28/11/26.
//

#include "ServoMotor.h"
#include <Arduino.h>
#include "config/PrinterConfig.h"

ServoMotor::ServoMotor(Pin signalPin) : signalPin(gpio(signalPin)) {}

void ServoMotor::setup() {
    ESP32PWM::allocateTimer(0);
    servo.setPeriodHertz(50);
    servo.attach(signalPin, PrinterConfig::SERVO_MIN_PULSE_US, PrinterConfig::SERVO_MAX_PULSE_US);
    rest();
}

void ServoMotor::punch() {
    servo.write(PrinterConfig::SERVO_PUNCH_ANGLE);
    delay(PrinterConfig::SERVO_PUNCH_MS);
    servo.write(PrinterConfig::SERVO_REST_ANGLE);
    delay(PrinterConfig::SERVO_RELEASE_MS);
}

void ServoMotor::rest() {
    servo.write(PrinterConfig::SERVO_REST_ANGLE);
}
