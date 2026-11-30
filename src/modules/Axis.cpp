//
// Created by Lucas Nóbrega on 28/11/26.
//

#include "Axis.h"
#include <Arduino.h>
#include "config/PrinterConfig.h"

Axis::Axis(DcMotor &motor, OpticalEncoder &encoder, uint8_t speed, uint8_t homingSpeed,
           MotorState forwardDirection)
    : motor(motor), encoder(encoder), speed(speed), homingSpeed(homingSpeed),
      forwardDirection(forwardDirection), currentPosition(0) {}

void Axis::setup() {
    motor.setup();
    encoder.setup();
}

bool Axis::moveHoles(uint16_t holes, MotorState direction) {
    if (holes == 0 || direction == STOP) return true;

    encoder.resetPulses();
    uint32_t seen = 0;
    uint32_t lastPulseAt = millis();

    motor.start(direction, speed);

    while (seen < holes) {
        encoder.update();

        const uint32_t pulses = encoder.getPulses();
        if (pulses != seen) {
            seen = pulses;
            lastPulseAt = millis();
        } else if (millis() - lastPulseAt > PrinterConfig::MOVE_TIMEOUT_MS) {
            halt();
            return false;
        }

        delay(1);
    }

    halt();
    applyTravel(holes, direction);
    return true;
}

bool Axis::moveTo(uint16_t targetHole) {
    if (targetHole == currentPosition) return true;

    if (targetHole > currentPosition) {
        return moveHoles(targetHole - currentPosition, forwardDirection);
    }
    return moveHoles(currentPosition - targetHole, opposite(forwardDirection));
}

bool Axis::home() {
    encoder.resetPulses();
    uint32_t seen = 0;
    const uint32_t startedAt = millis();
    uint32_t lastPulseAt = startedAt;

    motor.start(opposite(forwardDirection), homingSpeed);

    while (true) {
        encoder.update();

        const uint32_t pulses = encoder.getPulses();
        if (pulses != seen) {
            seen = pulses;
            lastPulseAt = millis();
        }

        if (millis() - lastPulseAt > PrinterConfig::HOMING_STALL_MS) break;

        if (millis() - startedAt > PrinterConfig::HOMING_MAX_MS) {
            halt();
            return false;
        }

        delay(1);
    }

    halt();
    currentPosition = 0;
    return true;
}

uint16_t Axis::getPosition() const {
    return currentPosition;
}

void Axis::halt() {
    motor.brake();
    delay(PrinterConfig::BRAKE_MS);
    motor.stop();
    delay(PrinterConfig::SETTLE_MS);
}

void Axis::applyTravel(uint16_t holes, MotorState direction) {
    if (direction == forwardDirection) {
        currentPosition += holes;
    } else {
        currentPosition = holes >= currentPosition ? 0 : currentPosition - holes;
    }
}
