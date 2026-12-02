//
// Created by Lucas Nóbrega on 28/11/26.
//

#ifndef UNTITLED1_PRINTERSTATE_H
#define UNTITLED1_PRINTERSTATE_H

#include <cstdint>

enum class PrinterState : uint8_t {
    IDLE = 0,
    PENDING = 1,
    PRINTING = 2,
    FAILED = 3,
    CALIBRATING = 4,
};

#endif //UNTITLED1_PRINTERSTATE_H
