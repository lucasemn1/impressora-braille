//
// Created by Lucas Nóbrega on 28/11/26.
//

#ifndef UNTITLED1_BRAILLEDOT_H
#define UNTITLED1_BRAILLEDOT_H

#include <cstdint>

enum BrailleDot : uint8_t {
    DOT_1 = 1 << 0,
    DOT_2 = 1 << 1,
    DOT_3 = 1 << 2,
    DOT_4 = 1 << 3,
    DOT_5 = 1 << 4,
    DOT_6 = 1 << 5,
};

constexpr uint8_t BRAILLE_ROWS_PER_CELL = 3;

inline uint8_t leftDotMask(uint8_t row) {
    return static_cast<uint8_t>(1 << row);
}

inline uint8_t rightDotMask(uint8_t row) {
    return static_cast<uint8_t>(1 << (row + BRAILLE_ROWS_PER_CELL));
}

#endif //UNTITLED1_BRAILLEDOT_H
