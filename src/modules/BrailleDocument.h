//
// Created by Lucas Nóbrega on 28/11/26.
//

#ifndef UNTITLED1_BRAILLEDOCUMENT_H
#define UNTITLED1_BRAILLEDOCUMENT_H

#include <cstdint>
#include "config/PrinterConfig.h"

class BrailleDocument {
public:
    BrailleDocument();

    bool parseUnicode(const char *utf8);

    void clear();

    uint8_t getLineCount() const;

    uint8_t getCellCount(uint8_t line) const;

    uint8_t getCell(uint8_t line, uint8_t index) const;

private:
    uint8_t cells[PrinterConfig::MAX_LINES][PrinterConfig::CELLS_PER_LINE];
    uint8_t counts[PrinterConfig::MAX_LINES];
    uint8_t lines;

    bool pushCell(uint8_t pattern);

    bool breakLine();
};

#endif //UNTITLED1_BRAILLEDOCUMENT_H
