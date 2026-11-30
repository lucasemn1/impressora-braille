//
// Created by Lucas Nóbrega on 28/11/26.
//

#ifndef UNTITLED1_MOTORSTATE_H
#define UNTITLED1_MOTORSTATE_H

#include <cstdint>

enum MotorState : uint8_t {
    CW = 1,
    CCW = 2,
    STOP = 0
};

inline MotorState opposite(MotorState state) {
    if (state == CW) return CCW;
    if (state == CCW) return CW;
    return STOP;
}

#endif //UNTITLED1_MOTORSTATE_H
