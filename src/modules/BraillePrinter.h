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

/**
 * Orquestra a impressao de um documento braille.
 *
 * CONTRATO DE ESPELHAMENTO: a puncao vem do verso da folha, entao o papel e
 * lido do lado oposto ao que foi impresso e a imagem tem de sair espelhada no
 * sentido horizontal. Esse espelhamento e responsabilidade do front: o
 * braille_unicode que chega pela API ja vem espelhado e esta classe imprime
 * exatamente o que recebe, celula por celula, da esquerda para a direita.
 *
 * Nao adicione inversao aqui. Espelhar nos dois lados cancela o efeito.
 *
 * O espelho correto tem duas componentes, e as duas sao do front:
 *   1. a ordem das celulas na linha inverte;
 *   2. dentro de cada celula as colunas trocam (pontos 1,2,3 <-> 4,5,6).
 *
 * O pivo da inversao e a largura da linha em hardware (CELLS_PER_LINE),
 * publicada em /api/status como cells_per_line. Inverter em torno do
 * comprimento do texto, e nao da largura da linha, joga toda linha curta para
 * a margem oposta quando a folha e virada.
 */
class BraillePrinter {
public:
    BraillePrinter(Axis &xAxis, Axis &yAxis, ServoMotor &servo);

    void setup();

    /**
     * Calibra a velocidade do eixo X contra as aberturas da fita. Bloqueia por
     * varias varreduras do curso, entao roda fora do setup() para nao atrasar a
     * subida do servidor.
     */
    bool calibrate();

    bool submitJob(const char *brailleUnicode);

    void processPendingJob();

    bool isReady() const;

    bool moveServo(uint8_t angle);

    bool testPunch(uint8_t angle, uint16_t holdMs);

    long driveAxis(bool useX, MotorState direction, uint8_t speed, uint32_t durationMs);

    const char *getStatusMessage() const;

private:
    Axis &xAxis;
    Axis &yAxis;
    ServoMotor &servo;
    BrailleDocument document;

    volatile PrinterState state;
    const char *message;
    bool forward;

    uint8_t lineDotsTotal;
    uint8_t lineDotsDone;

    bool prepareForJob();

    bool printInternalRow(uint8_t line, uint8_t row);

    bool punchAt(uint8_t line, uint8_t cellIndex, uint8_t dot, uint16_t hole);

    uint8_t countLineDots(uint8_t line) const;

    static uint16_t holeOfColumn(uint8_t cellIndex, bool rightColumn);
};

#endif //UNTITLED1_BRAILLEPRINTER_H
