//
// Created by Lucas Nóbrega on 28/11/26.
//

#ifndef UNTITLED1_PRINTERCONFIG_H
#define UNTITLED1_PRINTERCONFIG_H

#include <Arduino.h>
#include "enums/MotorState.h"

namespace PrinterConfig {
    constexpr uint16_t X_TOTAL_HOLES = 54;
    constexpr uint8_t X_HOMING_BACKOFF_HOLES = 2;

    // O X posiciona contando as aberturas da fita (malha fechada). O passo
    // medido e de 6,6 mm por abertura, entao a geometria horizontal fica presa
    // a essa grade -- nao da para expressar os 2,6 mm da norma braille.
    constexpr float X_HOLE_PITCH_MM = 6.6f;

    constexpr uint8_t X_MARGIN_HOLES = 1;
    constexpr uint8_t X_CELL_COLUMN_SPACING = 1;
    constexpr uint8_t X_CELL_SPACING = 2;

    constexpr uint8_t X_CELL_PITCH = X_CELL_COLUMN_SPACING + X_CELL_SPACING;
    constexpr uint8_t CELLS_PER_LINE =
        (X_TOTAL_HOLES - X_HOMING_BACKOFF_HOLES - 2 * X_MARGIN_HOLES - X_CELL_COLUMN_SPACING)
        / X_CELL_PITCH + 1;

    constexpr MotorState X_FORWARD = CW;
    constexpr MotorState Y_FORWARD = CW;

    // Abaixo de MOTOR_MIN_SPEED o motor nao tem torque para mover o carrinho de
    // forma util, entao toda velocidade de trabalho fica acima disso.
    constexpr uint8_t MOTOR_MIN_SPEED = 190;

    constexpr uint8_t X_SPEED = 220;
    constexpr uint8_t X_HOMING_SPEED = 200;

    // O avanco de papel e por tempo, nao por abertura da fita: a fita do Y nao
    // tem passo que divida 2,5 mm.
    //
    // A referencia TEM de ser medida na escala de operacao (dezenas de ms). A
    // primeira calibracao usou 500 ms -> 84,6 mm e errou feio: extrapolada para
    // 15 ms, previa 2,5 mm e entregou 1,7 mm. Em 500 ms a rampa de aceleracao e
    // uma fracao pequena do percurso; em 15 ms o motor esta inteiro dentro dela.
    //
    // Referencia atual, medida a 15 ms: 1,7 mm.
    //
    // A taxa so vale na velocidade em que foi medida, por isso Y_SPEED esta
    // amarrado a calibracao. Mudar Y_SPEED exige remedir Y_CALIBRATION_MM.
    constexpr uint8_t Y_SPEED = 250;
    constexpr uint32_t Y_CALIBRATION_MS = 15;
    constexpr float Y_CALIBRATION_MM = 1.7f;

    // Puxada inicial, para engatar a folha antes do primeiro ponto.
    // ATENCAO: duracao nao medida, chutada igual a da soltura. Ajustar.
    constexpr uint32_t Y_PAPER_LOAD_MS = 1000;

    // Soltura da folha ao fim do trabalho.
    constexpr uint32_t Y_PAPER_RELEASE_MS = 4000;

    // Deslocamentos verticais do braille.
    constexpr float Y_DOT_ROW_MM = 3.5f;      // entre fileiras do mesmo caractere
    constexpr float Y_LINE_ADVANCE_MM = 3.0f; // de uma linha de caracteres para a seguinte

    /** Tempo de acionamento do motor Y para deslocar o papel em mm. */
    constexpr uint32_t yMillisForMm(float mm) {
        return static_cast<uint32_t>(mm * Y_CALIBRATION_MS / Y_CALIBRATION_MM + 0.5f);
    }

    constexpr uint16_t BRAKE_MS = 25;
    constexpr uint16_t SETTLE_MS = 60;

    // Arranque: PWM cheio nos primeiros milissegundos de cada acionamento, para
    // vencer o atrito estatico. Sem isso um pulso curto (o avanco de papel fica
    // na casa dos 20 ms) nao tira o motor do lugar sob carga.
    constexpr uint8_t MOTOR_KICK_SPEED = 255;
    constexpr uint32_t MOTOR_KICK_MS = 12;

    // Fim de trilho: o eixo mede o intervalo entre as aberturas da fita enquanto
    // anda. Ficar STALL_HOLES aberturas sem contar nada significa que o carrinho
    // chegou ao fim do trilho (ou travou).
    constexpr uint8_t STALL_HOLES = 4;
    // Piso do intervalo medido, para que ruido de leitura nao aperte a janela.
    constexpr uint32_t MIN_HOLE_INTERVAL_MS = 20;
    // Antes do primeiro furo nao ha intervalo medido: janela para o motor sair
    // da inercia e a fita entregar a primeira abertura.
    constexpr uint32_t FIRST_HOLE_MAX_MS = 1500;

    constexpr uint32_t HOMING_MAX_MS = 15000;

    // Antes de procurar o batente, o eixo se afasta dele. Com o carrinho ja
    // encostado a varredura nao contaria abertura nenhuma, e isso seria
    // indistinguivel de leitor optico morto.
    constexpr uint8_t HOMING_APPROACH_HOLES = 3;

    // Calibracao inicial do eixo X: varre a fita inteira nos dois sentidos e
    // confere se a contagem fecha com X_TOTAL_HOLES nas duas passadas. Faltando
    // abertura, a velocidade esta alta demais para o leitor acompanhar e a
    // varredura repete mais devagar, ate achar a maior velocidade confiavel.
    //
    // A busca so pode descer ate MOTOR_MIN_SPEED, ou seja, a faixa util e
    // estreita (190-255). Se nem na minima a contagem fechar, nao ha margem de
    // velocidade para ganhar: o caminho e contar por interrupcao.
    constexpr uint8_t CALIBRATION_MIN_SPEED = MOTOR_MIN_SPEED;
    constexpr uint8_t CALIBRATION_SPEED_STEP = 10;
    constexpr uint8_t CALIBRATION_TOLERANCE_HOLES = 1;

    // A agulha desce quando o angulo diminui, entao a puncao fica ABAIXO do
    // descanso. Curso de 20 graus.
    constexpr uint8_t SERVO_REST_ANGLE = 35;
    constexpr uint8_t SERVO_PUNCH_ANGLE = 0;
    // Posicao em que a agulha fica entre os pontos, depois de soltar a puncao.
    // Separada do descanso, que e a posicao de parqueamento do eixo.
    constexpr uint8_t SERVO_RELEASE_ANGLE = 35;
    constexpr uint16_t SERVO_PUNCH_MS = 300;
    constexpr uint16_t SERVO_RELEASE_MS = 180;
    constexpr uint16_t SERVO_MIN_PULSE_US = 300;
    constexpr uint16_t SERVO_MAX_PULSE_US = 2400;

    constexpr uint32_t ENCODER_DEBOUNCE_US = 600;
    constexpr uint8_t ENCODER_BLOCKED_LEVEL = HIGH;

    constexpr uint8_t MAX_LINES = 120;
}

#endif //UNTITLED1_PRINTERCONFIG_H
