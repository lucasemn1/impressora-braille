//
// Created by Lucas Nóbrega on 28/11/26.
//

#ifndef UNTITLED1_OPTICALENCODER_H
#define UNTITLED1_OPTICALENCODER_H

#include <functional>
#include "enums/OpticalEncoderState.h"

typedef std::function<void(OpticalEncoderState state)> OnStateChange;

class OpticalEncoder {
public:
    int port;
    OnStateChange onStateChange;
    OpticalEncoderState state;

    OpticalEncoder(int port, OnStateChange callback);

    void setup();

    OpticalEncoderState getState();

    void setState(OpticalEncoderState newState);
};

#endif //UNTITLED1_OPTICALENCODER_H
