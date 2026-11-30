//
// Created by Lucas Nóbrega on 28/11/26.
//

#ifndef UNTITLED1_PRINTERCONFIG_H
#define UNTITLED1_PRINTERCONFIG_H

#include <Arduino.h>
#include "enums/MotorState.h"

namespace PrinterConfig {
    constexpr uint16_t X_TOTAL_HOLES = 54;
    constexpr uint8_t X_MARGIN_HOLES = 1;
    constexpr uint8_t X_CELL_COLUMN_SPACING = 1;
    constexpr uint8_t X_CELL_SPACING = 2;
    constexpr uint8_t X_CELL_PITCH = X_CELL_COLUMN_SPACING + X_CELL_SPACING;
    constexpr uint8_t CELLS_PER_LINE =
        (X_TOTAL_HOLES - 2 * X_MARGIN_HOLES - X_CELL_COLUMN_SPACING) / X_CELL_PITCH + 1;

    constexpr uint8_t Y_DOT_ROW_HOLES = 1;
    constexpr uint8_t Y_LINE_GAP_HOLES = 2;

    constexpr MotorState X_FORWARD = CW;
    constexpr MotorState Y_FORWARD = CW;

    constexpr uint8_t X_SPEED = 170;
    constexpr uint8_t Y_SPEED = 190;
    constexpr uint8_t X_HOMING_SPEED = 130;

    constexpr uint16_t BRAKE_MS = 25;
    constexpr uint16_t SETTLE_MS = 60;
    constexpr uint32_t MOVE_TIMEOUT_MS = 2000;
    constexpr uint32_t HOMING_STALL_MS = 350;
    constexpr uint32_t HOMING_MAX_MS = 15000;

    constexpr uint8_t SERVO_REST_ANGLE = 10;
    constexpr uint8_t SERVO_PUNCH_ANGLE = 70;
    constexpr uint16_t SERVO_PUNCH_MS = 180;
    constexpr uint16_t SERVO_RELEASE_MS = 180;
    constexpr uint16_t SERVO_MIN_PULSE_US = 500;
    constexpr uint16_t SERVO_MAX_PULSE_US = 2400;

    constexpr uint32_t ENCODER_DEBOUNCE_US = 600;
    constexpr uint8_t ENCODER_BLOCKED_LEVEL = HIGH;

    constexpr uint8_t MAX_LINES = 120;
}

#endif //UNTITLED1_PRINTERCONFIG_H
