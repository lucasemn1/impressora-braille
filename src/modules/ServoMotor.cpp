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
    punchWith(PrinterConfig::SERVO_PUNCH_ANGLE, PrinterConfig::SERVO_PUNCH_MS);
}

void ServoMotor::punchWith(uint8_t angle, uint16_t holdMs) {
    servo.write(angle);
    delay(holdMs);
    servo.write(PrinterConfig::SERVO_RELEASE_ANGLE);
    delay(PrinterConfig::SERVO_RELEASE_MS);
}

void ServoMotor::rest() {
    servo.write(PrinterConfig::SERVO_REST_ANGLE);
}

void ServoMotor::moveTo(uint8_t angle) {
    servo.write(angle);
}
