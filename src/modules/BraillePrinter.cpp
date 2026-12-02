//
// Created by Lucas Nóbrega on 28/11/26.
//

#include "BraillePrinter.h"
#include <Arduino.h>
#include "config/PrinterConfig.h"
#include "enums/BrailleDot.h"

BraillePrinter::BraillePrinter(Axis &xAxis, Axis &yAxis, ServoMotor &servo)
    : xAxis(xAxis), yAxis(yAxis), servo(servo), state(PrinterState::IDLE),
      message("Pronta"), forward(true), lineDotsTotal(0), lineDotsDone(0) {}

void BraillePrinter::setup() {
    xAxis.setup();
    yAxis.setup();
    servo.setup();
}

bool BraillePrinter::calibrate() {
    if (!isReady()) return false;

    message = "Calibrando o eixo X";
    state = PrinterState::CALIBRATING;

    Serial.println("\n=== Calibracao do eixo X ===");

    const AxisCalibration result = xAxis.calibrateSpeed(PrinterConfig::X_TOTAL_HOLES);

    if (result.ok) {
        Serial.printf("=== Calibrado: speed %u, %u aberturas, %u ms por abertura ===\n\n",
                      result.speed, result.holesOutward, result.holeIntervalMs);
        message = "Pronta";
        state = PrinterState::IDLE;
        return true;
    }

    Serial.println("=== Calibracao falhou ===\n");
    message = "Falha na calibracao do eixo X: verifique o leitor optico e a fita";
    state = PrinterState::FAILED;
    return false;
}

bool BraillePrinter::submitJob(const char *brailleUnicode) {
    if (!isReady()) return false;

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

    const uint8_t totalLines = document.getLineCount();
    Serial.printf("\n=== Impressao iniciada: %u linha(s) ===\n", totalLines);

    bool ok = prepareForJob();

    if (ok) {
        Serial.printf("puxando o papel (%u ms)\n", PrinterConfig::Y_PAPER_LOAD_MS);
        yAxis.drive(PrinterConfig::Y_FORWARD, PrinterConfig::Y_SPEED,
                    PrinterConfig::Y_PAPER_LOAD_MS);
    }

    forward = true;

    for (uint8_t line = 0; ok && line < totalLines; line++) {
        lineDotsTotal = countLineDots(line);
        lineDotsDone = 0;

        Serial.printf("--- linha %u/%u: %u celula(s), %u ponto(s) ---\n",
                      line + 1, totalLines, document.getCellCount(line), lineDotsTotal);

        for (uint8_t row = 0; row < BRAILLE_ROWS_PER_CELL; row++) {
            Serial.printf("fileira %u/%u, sentido %s\n",
                          row + 1, BRAILLE_ROWS_PER_CELL, forward ? "ida" : "volta");

            // Fim do trilho no meio da fileira nao aborta: inverte o sentido e
            // segue, como pedido. Os pontos que nao couberam ficam de fora.
            if (!printInternalRow(line, row)) {
                Serial.println("invertendo o sentido apos o fim do trilho");
            }

            // Serpentina: cada fileira anda no sentido oposto a anterior, entao
            // o carrinho nao precisa voltar ao zero entre fileiras.
            forward = !forward;

            const bool lastRow = (row == BRAILLE_ROWS_PER_CELL - 1);
            const bool lastLine = (line == totalLines - 1);
            if (lastRow && lastLine) break;

            // Avanco por tempo: ver a calibracao em PrinterConfig.h. Nao ha como
            // conferir o deslocamento, porque nesses tempos curtos quase nenhuma
            // abertura da fita do Y passa pelo leitor.
            const float advanceMm = lastRow ? PrinterConfig::Y_LINE_ADVANCE_MM
                                            : PrinterConfig::Y_DOT_ROW_MM;
            const uint32_t advanceMs = PrinterConfig::yMillisForMm(advanceMm);

            const uint32_t pulses = yAxis.drive(PrinterConfig::Y_FORWARD,
                                                PrinterConfig::Y_SPEED, advanceMs);

            Serial.printf("avancando papel %.1f mm (%u ms, %u abertura(s) vista(s))\n",
                          advanceMm, advanceMs, pulses);
        }
    }

    if (ok) {
        Serial.printf("soltando o papel (%u ms)\n", PrinterConfig::Y_PAPER_RELEASE_MS);
        yAxis.drive(PrinterConfig::Y_FORWARD, PrinterConfig::Y_SPEED,
                    PrinterConfig::Y_PAPER_RELEASE_MS);

        message = "Impressão concluída";
        Serial.println("=== Impressao concluida ===\n");
    } else {
        Serial.printf("=== Impressao abortada: %s ===\n\n", message);
    }

    state = ok ? PrinterState::IDLE : PrinterState::FAILED;
}

bool BraillePrinter::isReady() const {
    return state == PrinterState::IDLE || state == PrinterState::FAILED;
}

bool BraillePrinter::moveServo(uint8_t angle) {
    if (!isReady()) return false;

    servo.moveTo(angle);
    return true;
}

bool BraillePrinter::testPunch(uint8_t angle, uint16_t holdMs) {
    if (!isReady()) return false;

    message = "Teste de pulsao";
    state = PrinterState::PRINTING;

    servo.punchWith(angle, holdMs);
    Serial.printf("pulsao: angulo %u por %u ms\n", angle, holdMs);

    message = "Pronta";
    state = PrinterState::IDLE;
    return true;
}

long BraillePrinter::driveAxis(bool useX, MotorState direction, uint8_t speed, uint32_t durationMs) {
    if (!isReady()) return -1;

    message = "Teste de eixo";
    state = PrinterState::PRINTING;

    Axis &axis = useX ? xAxis : yAxis;
    const uint32_t pulses = axis.drive(direction, speed, durationMs);

    Serial.printf("teste eixo %s: speed %u por %u ms -> %u furo(s)\n",
                  useX ? "X" : "Y", speed, durationMs, pulses);

    message = "Pronta";
    state = PrinterState::IDLE;
    return static_cast<long>(pulses);
}

const char *BraillePrinter::getStatusMessage() const {
    return message;
}

bool BraillePrinter::prepareForJob() {
    // A agulha vem antes do carrinho: /api/servo pode ter deixado o servo em
    // qualquer angulo, e descer o carrinho com a agulha fora do descanso
    // arrastaria a ponta pela folha durante todo o curso de alinhamento.
    Serial.printf("Agulha para o descanso (%u graus)\n", PrinterConfig::SERVO_REST_ANGLE);
    servo.rest();
    delay(PrinterConfig::SERVO_RELEASE_MS);

    Serial.println("Alinhando o carrinho a esquerda");

    if (!xAxis.home(PrinterConfig::X_HOMING_BACKOFF_HOLES)) {
        Serial.println("ERRO: batente do eixo X nao encontrado");
        message = "Falha no alinhamento do eixo X";
        return false;
    }

    Serial.printf("Carrinho alinhado a esquerda (posicao %u)\n", xAxis.getPosition());
    return true;
}

bool BraillePrinter::printInternalRow(uint8_t line, uint8_t row) {
    const uint8_t cells = document.getCellCount(line);
    const uint8_t leftMask = leftDotMask(row);
    const uint8_t rightMask = rightDotMask(row);
    const uint8_t leftDot = row + 1;
    const uint8_t rightDot = row + 1 + BRAILLE_ROWS_PER_CELL;

    if (forward) {
        for (uint8_t i = 0; i < cells; i++) {
            const uint8_t pattern = document.getCell(line, i);

            if (pattern & leftMask && !punchAt(line, i, leftDot, holeOfColumn(i, false))) return false;
            if (pattern & rightMask && !punchAt(line, i, rightDot, holeOfColumn(i, true))) return false;
        }
        return true;
    }

    for (int16_t i = static_cast<int16_t>(cells) - 1; i >= 0; i--) {
        const uint8_t index = static_cast<uint8_t>(i);
        const uint8_t pattern = document.getCell(line, index);

        if (pattern & rightMask && !punchAt(line, index, rightDot, holeOfColumn(index, true))) return false;
        if (pattern & leftMask && !punchAt(line, index, leftDot, holeOfColumn(index, false))) return false;
    }
    return true;
}

bool BraillePrinter::punchAt(uint8_t line, uint8_t cellIndex, uint8_t dot, uint16_t hole) {
    if (!xAxis.moveTo(hole)) {
        // STALL_HOLES aberturas sem contagem: fim do trilho. Quem trata a
        // inversao de sentido e printInternalRow, pelo retorno falso.
        Serial.printf("fim do trilho antes do furo %u (parou em %u)\n",
                      hole, xAxis.getPosition());
        return false;
    }

    servo.punch();
    lineDotsDone++;

    Serial.printf("caractere %u, linha %u, ponto %u, furo %u -> %u/%u da linha\n",
                  cellIndex + 1, line + 1, dot, hole, lineDotsDone, lineDotsTotal);
    return true;
}

uint8_t BraillePrinter::countLineDots(uint8_t line) const {
    uint8_t total = 0;
    const uint8_t cells = document.getCellCount(line);

    for (uint8_t i = 0; i < cells; i++) {
        uint8_t pattern = document.getCell(line, i);

        while (pattern) {
            total += pattern & 1;
            pattern >>= 1;
        }
    }

    return total;
}

uint16_t BraillePrinter::holeOfColumn(uint8_t cellIndex, bool rightColumn) {
    return PrinterConfig::X_MARGIN_HOLES
           + cellIndex * PrinterConfig::X_CELL_PITCH
           + (rightColumn ? PrinterConfig::X_CELL_COLUMN_SPACING : 0);
}
