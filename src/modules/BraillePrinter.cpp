//
// Created by Lucas Nóbrega on 28/11/26.
//

#include "BraillePrinter.h"
#include "config/PrinterConfig.h"
#include "enums/BrailleDot.h"

BraillePrinter::BraillePrinter(Axis &xAxis, Axis &yAxis, ServoMotor &servo)
    : xAxis(xAxis), yAxis(yAxis), servo(servo), state(PrinterState::IDLE),
      message("Pronta"), forward(true) {}

void BraillePrinter::setup() {
    xAxis.setup();
    yAxis.setup();
    servo.setup();
}

bool BraillePrinter::submitJob(const char *brailleUnicode) {
    if (state == PrinterState::PENDING || state == PrinterState::PRINTING) return false;

    if (!document.parseUnicode(brailleUnicode)) {
        message = "Documento braille vazio ou acima do limite de linhas";
        state = PrinterState::FAILED;
        return false;
    }

    message = "Trabalho na fila";
    state = PrinterState::PENDING;
    return true;
}

void BraillePrinter::processPendingJob() {
    if (state != PrinterState::PENDING) return;

    message = "Imprimindo";
    state = PrinterState::PRINTING;

    bool ok = xAxis.home();
    if (!ok) message = "Falha no referenciamento do eixo X";

    forward = true;
    const uint8_t totalLines = document.getLineCount();

    for (uint8_t line = 0; ok && line < totalLines; line++) {
        for (uint8_t row = 0; row < BRAILLE_ROWS_PER_CELL; row++) {
            ok = printInternalRow(line, row);
            if (!ok) break;

            forward = !forward;

            const bool lastRow = (row == BRAILLE_ROWS_PER_CELL - 1);
            const bool lastLine = (line == totalLines - 1);
            if (lastRow && lastLine) break;

            const uint16_t advance = PrinterConfig::Y_DOT_ROW_HOLES
                                     + (lastRow ? PrinterConfig::Y_LINE_GAP_HOLES : 0);

            if (!yAxis.moveHoles(advance, PrinterConfig::Y_FORWARD)) {
                message = "Falha no avanço do papel";
                ok = false;
                break;
            }
        }
    }

    if (ok) message = "Impressão concluída";
    state = ok ? PrinterState::IDLE : PrinterState::FAILED;
}

bool BraillePrinter::isReady() const {
    return state == PrinterState::IDLE || state == PrinterState::FAILED;
}

const char *BraillePrinter::getStatusMessage() const {
    return message;
}

bool BraillePrinter::printInternalRow(uint8_t line, uint8_t row) {
    const uint8_t cells = document.getCellCount(line);
    const uint8_t leftMask = leftDotMask(row);
    const uint8_t rightMask = rightDotMask(row);

    if (forward) {
        for (uint8_t i = 0; i < cells; i++) {
            const uint8_t pattern = document.getCell(line, i);
            if (pattern & leftMask && !punchAt(holeOfColumn(i, false))) return false;
            if (pattern & rightMask && !punchAt(holeOfColumn(i, true))) return false;
        }
        return true;
    }

    for (int16_t i = static_cast<int16_t>(cells) - 1; i >= 0; i--) {
        const uint8_t index = static_cast<uint8_t>(i);
        const uint8_t pattern = document.getCell(line, index);
        if (pattern & rightMask && !punchAt(holeOfColumn(index, true))) return false;
        if (pattern & leftMask && !punchAt(holeOfColumn(index, false))) return false;
    }
    return true;
}

bool BraillePrinter::punchAt(uint16_t hole) {
    if (!xAxis.moveTo(hole)) {
        message = "Falha no posicionamento do carrinho";
        return false;
    }

    servo.punch();
    return true;
}

uint16_t BraillePrinter::holeOfColumn(uint8_t cellIndex, bool rightColumn) {
    return PrinterConfig::X_MARGIN_HOLES
           + cellIndex * PrinterConfig::X_CELL_PITCH
           + (rightColumn ? PrinterConfig::X_CELL_COLUMN_SPACING : 0);
}
