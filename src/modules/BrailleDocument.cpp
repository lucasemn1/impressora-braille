//
// Created by Lucas Nóbrega on 28/11/26.
//

#include "BrailleDocument.h"

BrailleDocument::BrailleDocument() : cells{}, counts{}, lines(1) {}

void BrailleDocument::clear() {
    lines = 1;
    counts[0] = 0;
}

bool BrailleDocument::parseUnicode(const char *utf8) {
    clear();
    if (!utf8) return false;

    const uint8_t *p = reinterpret_cast<const uint8_t *>(utf8);

    while (*p) {
        if (*p == '\n') {
            if (!breakLine()) return false;
            p++;
            continue;
        }

        if (p[0] == 0xE2 && p[1] == 0xA0 && (p[2] & 0xC0) == 0x80) {
            if (!pushCell(p[2] & 0x3F)) return false;
            p += 3;
            continue;
        }

        p++;
    }

    while (lines > 1 && counts[lines - 1] == 0) lines--;

    return counts[0] > 0 || lines > 1;
}

uint8_t BrailleDocument::getLineCount() const {
    return lines;
}

uint8_t BrailleDocument::getCellCount(uint8_t line) const {
    return line < lines ? counts[line] : 0;
}

uint8_t BrailleDocument::getCell(uint8_t line, uint8_t index) const {
    if (line >= lines || index >= counts[line]) return 0;
    return cells[line][index];
}

bool BrailleDocument::pushCell(uint8_t pattern) {
    uint8_t current = lines - 1;

    if (counts[current] >= PrinterConfig::CELLS_PER_LINE) {
        if (!breakLine()) return false;
        current = lines - 1;
    }

    cells[current][counts[current]++] = pattern;
    return true;
}

bool BrailleDocument::breakLine() {
    if (lines >= PrinterConfig::MAX_LINES) return false;
    counts[lines] = 0;
    lines++;
    return true;
}
