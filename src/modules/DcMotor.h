//
// Created by Lucas Nóbrega on 28/11/26.
//

#include <cstdint>
#include "enums/MotorState.h"
#ifndef UNTITLED1_DCMOTOR_H
#define UNTITLED1_DCMOTOR_H

class DcMotor {
public:
    int enaPin;
    int in1Pin;
    int in2Pin;
    MotorState state;

    DcMotor(int enaPin, int in1Pin, int in2Pin);

    void setup();

    MotorState getState();

    void start(MotorState state);

    void stop();
};


#endif //UNTITLED1_DCMOTOR_H
