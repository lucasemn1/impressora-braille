//
// Created by Lucas Nóbrega on 28/11/26.
//

#ifndef UNTITLED1_DCMOTOR_H
#define UNTITLED1_DCMOTOR_H

#include <cstdint>
#include "enums/MotorState.h"
#include "enums/Pin.h"

class DcMotor {
public:
    DcMotor(Pin enaPin, Pin in1Pin, Pin in2Pin);

    void setup();

    MotorState getState() const;

    void start(MotorState newState, uint8_t speed = 255);

    void brake();

    void stop();

private:
    uint8_t enaPin;
    uint8_t in1Pin;
    uint8_t in2Pin;
    MotorState state;
};

#endif //UNTITLED1_DCMOTOR_H
