//
// Created by Lucas Nóbrega on 28/11/26.
//

#ifndef UNTITLED1_SERVOMOTOR_H
#define UNTITLED1_SERVOMOTOR_H

#include <cstdint>
#include <ESP32Servo.h>
#include "enums/Pin.h"

class ServoMotor {
public:
    explicit ServoMotor(Pin signalPin);

    void setup();

    void punch();

    void rest();

private:
    uint8_t signalPin;
    Servo servo;
};

#endif //UNTITLED1_SERVOMOTOR_H
