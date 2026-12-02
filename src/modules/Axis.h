//
// Created by Lucas Nóbrega on 28/11/26.
//

#ifndef UNTITLED1_AXIS_H
#define UNTITLED1_AXIS_H

#include <cstdint>
#include "DcMotor.h"
#include "OpticalEncoder.h"
#include "enums/MotorState.h"

/** Resultado da calibracao de velocidade de um eixo. */
struct AxisCalibration {
    bool ok;
    /** Maior velocidade em que as duas passadas fecharam a contagem. */
    uint8_t speed;
    /** Aberturas contadas na ida. */
    uint16_t holesOutward;
    /** Aberturas contadas na volta. */
    uint16_t holesBack;
    /** Intervalo medio entre aberturas na velocidade escolhida. */
    uint32_t holeIntervalMs;
};

class Axis {
public:
    Axis(DcMotor &motor, OpticalEncoder &encoder, uint8_t speed, uint8_t homingSpeed,
         MotorState forwardDirection);

    void setup();

    /**
     * Varre a fita inteira nos dois sentidos, da velocidade atual para baixo,
     * e adota a maior velocidade em que ida e volta contaram o mesmo numero de
     * aberturas (dentro da tolerancia de expectedHoles). Tambem guarda o
     * intervalo medido entre aberturas, usado como piso da janela de fim de
     * curso. Termina com o carrinho encostado no batente.
     */
    AxisCalibration calibrateSpeed(uint16_t expectedHoles);

    bool moveHoles(uint16_t holes, MotorState direction);

    bool moveTo(uint16_t targetHole);

    bool home(uint16_t backoffHoles);

    uint32_t drive(MotorState direction, uint8_t driveSpeed, uint32_t durationMs);

    uint16_t getPosition() const;

private:
    /**
     * Acompanha as aberturas da fita durante um movimento e mede o intervalo
     * entre elas, para decidir em "aberturas" (e nao em ms fixos) quando o eixo
     * parou de avancar.
     */
    struct PulseTracker {
        uint32_t seen;
        uint32_t firstPulseAt;
        uint32_t lastPulseAt;
        uint32_t intervalMs;
        /** Piso vindo da calibracao; 0 enquanto o eixo nao foi calibrado. */
        uint32_t baselineMs;

        void begin(OpticalEncoder &encoder, uint32_t baseline);

        void poll(OpticalEncoder &encoder);

        /** Intervalo medio ao longo de toda a varredura. */
        uint32_t meanIntervalMs() const;

        uint32_t stallWindowMs() const;

        bool stalled() const;
    };

    DcMotor &motor;
    OpticalEncoder &encoder;
    uint8_t speed;
    uint8_t homingSpeed;
    MotorState forwardDirection;
    uint16_t currentPosition;
    uint32_t calibratedIntervalMs;

    bool run(uint16_t holes, MotorState direction, uint8_t driveSpeed);

    bool sweepToEnd(MotorState direction, uint8_t driveSpeed, PulseTracker &tracker);

    bool findEnd(MotorState direction, uint8_t driveSpeed, PulseTracker &tracker);

    void halt();

    void applyTravel(uint16_t holes, MotorState direction);
};

#endif //UNTITLED1_AXIS_H
