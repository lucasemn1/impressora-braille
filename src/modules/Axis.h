//
// Created by Lucas Nóbrega on 28/11/26.
//

#ifndef UNTITLED1_AXIS_H
#define UNTITLED1_AXIS_H

#include <cstdint>
#include "DcMotor.h"
#include "OpticalEncoder.h"
#include "enums/MotorState.h"

class Axis {
public:
    Axis(DcMotor &motor, OpticalEncoder &encoder, uint8_t speed, uint8_t homingSpeed,
         MotorState forwardDirection);

    void setup();

    bool moveHoles(uint16_t holes, MotorState direction);

    bool moveTo(uint16_t targetHole);

    bool home();

    uint16_t getPosition() const;

private:
    DcMotor &motor;
    OpticalEncoder &encoder;
    uint8_t speed;
    uint8_t homingSpeed;
    MotorState forwardDirection;
    uint16_t currentPosition;

    void halt();

    void applyTravel(uint16_t holes, MotorState direction);
};

#endif //UNTITLED1_AXIS_H
