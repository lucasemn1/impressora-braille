//
// Created by Lucas Nóbrega on 28/11/26.
//

#ifndef UNTITLED1_BRAILLEPRINTER_H
#define UNTITLED1_BRAILLEPRINTER_H

#include <cstdint>
#include "Axis.h"
#include "BrailleDocument.h"
#include "ServoMotor.h"
#include "enums/PrinterState.h"

class BraillePrinter {
public:
    BraillePrinter(Axis &xAxis, Axis &yAxis, ServoMotor &servo);

    void setup();

    bool submitJob(const char *brailleUnicode);

    void processPendingJob();

    bool isReady() const;

    const char *getStatusMessage() const;

private:
    Axis &xAxis;
    Axis &yAxis;
    ServoMotor &servo;
    BrailleDocument document;

    volatile PrinterState state;
    const char *message;
    bool forward;

    bool printInternalRow(uint8_t line, uint8_t row);

    bool punchAt(uint16_t hole);

    static uint16_t holeOfColumn(uint8_t cellIndex, bool rightColumn);
};

#endif //UNTITLED1_BRAILLEPRINTER_H
