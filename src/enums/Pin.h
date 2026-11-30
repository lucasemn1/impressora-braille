//
// Created by Lucas Nóbrega on 28/11/26.
//

#ifndef UNTITLED1_PIN_H
#define UNTITLED1_PIN_H

#include <cstdint>

enum class Pin : uint8_t {
    X_MOTOR_ENA = 25,
    X_MOTOR_IN1 = 18,
    X_MOTOR_IN2 = 19,

    Y_MOTOR_ENB = 23,
    Y_MOTOR_IN3 = 21,
    Y_MOTOR_IN4 = 22,

    X_ENCODER = 33,
    Y_ENCODER = 35,

    SERVO = 32,
};

inline uint8_t gpio(Pin pin) {
    return static_cast<uint8_t>(pin);
}

#endif //UNTITLED1_PIN_H
