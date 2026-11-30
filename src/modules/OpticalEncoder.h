//
// Created by Lucas Nóbrega on 28/11/26.
//

#ifndef UNTITLED1_OPTICALENCODER_H
#define UNTITLED1_OPTICALENCODER_H

#include <cstdint>
#include <functional>
#include "enums/OpticalEncoderState.h"
#include "enums/Pin.h"

typedef std::function<void(OpticalEncoderState state)> OnStateChange;

class OpticalEncoder {
public:
    explicit OpticalEncoder(Pin pin, OnStateChange onStateChange = nullptr);

    void setup();

    void update();

    OpticalEncoderState getState() const;

    uint32_t getPulses() const;

    void resetPulses();

private:
    uint8_t pin;
    OnStateChange onStateChange;
    OpticalEncoderState state;
    uint32_t pulses;
    uint32_t lastChangeUs;

    OpticalEncoderState readPin() const;
};

#endif //UNTITLED1_OPTICALENCODER_H
