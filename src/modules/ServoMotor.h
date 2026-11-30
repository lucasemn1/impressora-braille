//
// Created by Lucas Nóbrega on 28/11/26.
//

#ifndef UNTITLED1_SERVOMOTOR_H
#define UNTITLED1_SERVOMOTOR_H
#include "enums/MotorState.h"

class ServoMotor {
public:
    int enPin;
    int pin1;
    int pin2;
    MotorState state;

    ServoMotor(int enPin, int pin1, int pin2);

    void setup();

    void go(MotorState state);

    void stop();
};


#endif //UNTITLED1_SERVOMOTOR_H
