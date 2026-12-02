//
// Created by Lucas Nóbrega on 28/11/26.
//

#include "Axis.h"
#include <Arduino.h>
#include "config/PrinterConfig.h"

void Axis::PulseTracker::begin(OpticalEncoder &encoder, uint32_t baseline) {
    encoder.resetPulses();
    seen = 0;
    intervalMs = 0;
    baselineMs = baseline;
    firstPulseAt = millis();
    lastPulseAt = firstPulseAt;
}

void Axis::PulseTracker::poll(OpticalEncoder &encoder) {
    encoder.update();

    const uint32_t pulses = encoder.getPulses();
    if (pulses == seen) return;

    const uint32_t now = millis();

    // Divide pelo numero de furos contados para sobreviver a uma leitura que
    // tenha pegado mais de uma abertura entre dois polls.
    intervalMs = (now - lastPulseAt) / (pulses - seen);

    if (seen == 0) firstPulseAt = now;

    seen = pulses;
    lastPulseAt = now;
}

uint32_t Axis::PulseTracker::meanIntervalMs() const {
    if (seen < 2) return 0;
    return (lastPulseAt - firstPulseAt) / (seen - 1);
}

uint32_t Axis::PulseTracker::stallWindowMs() const {
    if (seen == 0) return PrinterConfig::FIRST_HOLE_MAX_MS;

    // O piso calibrado protege a janela de um intervalo curto isolado, que de
    // outra forma a apertaria e viraria fim de curso falso na abertura seguinte.
    uint32_t interval = intervalMs;
    if (interval < baselineMs) interval = baselineMs;
    if (interval < PrinterConfig::MIN_HOLE_INTERVAL_MS) interval = PrinterConfig::MIN_HOLE_INTERVAL_MS;

    return interval * PrinterConfig::STALL_HOLES;
}

bool Axis::PulseTracker::stalled() const {
    return millis() - lastPulseAt > stallWindowMs();
}

Axis::Axis(DcMotor &motor, OpticalEncoder &encoder, uint8_t speed, uint8_t homingSpeed,
           MotorState forwardDirection)
    : motor(motor), encoder(encoder), speed(speed), homingSpeed(homingSpeed),
      forwardDirection(forwardDirection), currentPosition(0), calibratedIntervalMs(0) {}

void Axis::setup() {
    motor.setup();
    encoder.setup();
}

bool Axis::moveHoles(uint16_t holes, MotorState direction) {
    if (!run(holes, direction, speed)) return false;

    applyTravel(holes, direction);
    return true;
}

bool Axis::run(uint16_t holes, MotorState direction, uint8_t driveSpeed) {
    if (holes == 0 || direction == STOP) return true;

    PulseTracker tracker;
    tracker.begin(encoder, calibratedIntervalMs);

    motor.start(direction, driveSpeed);

    while (tracker.seen < holes) {
        tracker.poll(encoder);

        if (tracker.stalled()) {
            halt();
            return false;
        }

        delay(1);
    }

    halt();
    return true;
}

bool Axis::sweepToEnd(MotorState direction, uint8_t driveSpeed, PulseTracker &tracker) {
    tracker.begin(encoder, calibratedIntervalMs);

    const uint32_t startedAt = millis();

    motor.start(direction, driveSpeed);

    while (!tracker.stalled()) {
        tracker.poll(encoder);

        if (millis() - startedAt > PrinterConfig::HOMING_MAX_MS) {
            halt();
            Serial.printf("ERRO: %u ms de varredura sem achar o fim (%u abertura(s) contada(s))\n",
                          PrinterConfig::HOMING_MAX_MS, tracker.seen);
            return false;
        }

        delay(1);
    }

    halt();

    // Parar sem nunca ter contado uma abertura nao e batente: e encoder solto,
    // fiacao ruim, motor que nem saiu do lugar, ou carrinho que ja comecou
    // encostado no batente -- por isso findEnd() afasta antes de procurar.
    if (tracker.seen == 0) {
        Serial.println("ERRO: varredura nao contou nenhuma abertura");
        return false;
    }

    return true;
}

bool Axis::findEnd(MotorState direction, uint8_t driveSpeed, PulseTracker &tracker) {
    // Resultado ignorado de proposito: falhar aqui pode significar que o
    // carrinho esta no outro extremo, e nesse caso a varredura abaixo resolve.
    // Motor ou leitor realmente mortos caem na checagem de sweepToEnd().
    run(PrinterConfig::HOMING_APPROACH_HOLES, opposite(direction), driveSpeed);

    return sweepToEnd(direction, driveSpeed, tracker);
}

bool Axis::moveTo(uint16_t targetHole) {
    if (targetHole == currentPosition) return true;

    if (targetHole > currentPosition) {
        return moveHoles(targetHole - currentPosition, forwardDirection);
    }
    return moveHoles(currentPosition - targetHole, opposite(forwardDirection));
}

bool Axis::home(uint16_t backoffHoles) {
    PulseTracker tracker;

    if (!findEnd(opposite(forwardDirection), homingSpeed, tracker)) return false;

    currentPosition = 0;

    if (!run(backoffHoles, forwardDirection, homingSpeed)) return false;

    currentPosition = 0;
    return true;
}

AxisCalibration Axis::calibrateSpeed(uint16_t expectedHoles) {
    AxisCalibration result = {false, speed, 0, 0, 0};

    // Encosta no batente sem recuo, para o curso medido ser o da fita inteira.
    PulseTracker reference;
    if (!findEnd(opposite(forwardDirection), homingSpeed, reference)) {
        Serial.println("ERRO: batente nao encontrado, calibracao abortada");
        return result;
    }

    currentPosition = 0;

    for (int16_t trial = speed;
         trial >= PrinterConfig::CALIBRATION_MIN_SPEED;
         trial -= PrinterConfig::CALIBRATION_SPEED_STEP) {
        const uint8_t driveSpeed = static_cast<uint8_t>(trial);

        PulseTracker outward;
        PulseTracker back;

        // As duas varreduras rodam sempre, sem curto-circuito: a volta e o que
        // devolve o carrinho ao batente de origem, e toda tentativa depende de
        // comecar encostada nele. Pular a volta quando a ida falha deixaria o
        // carrinho no extremo oposto, e a tentativa seguinte mandaria ida de
        // novo contra o batente onde ja esta.
        const bool outwardOk = sweepToEnd(forwardDirection, driveSpeed, outward);
        const bool backOk = sweepToEnd(opposite(forwardDirection), driveSpeed, back);

        if (!outwardOk || !backOk) {
            Serial.printf("speed %u: varredura nao concluiu (ida %s, volta %s)\n",
                          driveSpeed, outwardOk ? "ok" : "falhou", backOk ? "ok" : "falhou");
            continue;
        }

        currentPosition = 0;

        const uint16_t outwardHoles = static_cast<uint16_t>(outward.seen);
        const uint16_t backHoles = static_cast<uint16_t>(back.seen);
        const uint32_t interval = outward.meanIntervalMs();

        // Ida e volta tem de concordar: perda aleatoria de abertura quebra a
        // igualdade, enquanto folga mecanica nas pontas afeta as duas igual.
        const bool agree = outwardHoles == backHoles;
        const uint16_t missing = outwardHoles < expectedHoles ? expectedHoles - outwardHoles : 0;
        const bool complete = missing <= PrinterConfig::CALIBRATION_TOLERANCE_HOLES;

        Serial.printf("speed %u: ida %u, volta %u (esperado %u), intervalo %u ms -> %s\n",
                      driveSpeed, outwardHoles, backHoles, expectedHoles, interval,
                      agree && complete ? "ok" : "contagem inconsistente");

        if (agree && complete) {
            speed = driveSpeed;
            calibratedIntervalMs = interval;
            result = {true, driveSpeed, outwardHoles, backHoles, interval};
            return result;
        }
    }

    Serial.printf("ERRO: nenhuma velocidade entre %u e %u contou a fita corretamente\n",
                  PrinterConfig::CALIBRATION_MIN_SPEED, speed);
    return result;
}

uint32_t Axis::drive(MotorState direction, uint8_t driveSpeed, uint32_t durationMs) {
    encoder.resetPulses();

    const uint32_t startedAt = millis();

    // Arranque com PWM cheio: ver MOTOR_KICK_MS. Em pulsos curtos o kick ocupa
    // o acionamento inteiro, que e justamente o que faz o motor sair do lugar.
    const uint32_t kickMs = durationMs < PrinterConfig::MOTOR_KICK_MS
                                ? durationMs
                                : PrinterConfig::MOTOR_KICK_MS;

    motor.start(direction, PrinterConfig::MOTOR_KICK_SPEED);

    while (millis() - startedAt < kickMs) {
        encoder.update();
        delay(1);
    }

    if (durationMs > kickMs) motor.start(direction, driveSpeed);

    while (millis() - startedAt < durationMs) {
        encoder.update();
        delay(1);
    }

    const uint32_t pulses = encoder.getPulses();
    halt();
    return pulses;
}

uint16_t Axis::getPosition() const {
    return currentPosition;
}

void Axis::halt() {
    motor.brake();
    delay(PrinterConfig::BRAKE_MS);
    motor.stop();
    delay(PrinterConfig::SETTLE_MS);
}

void Axis::applyTravel(uint16_t holes, MotorState direction) {
    if (direction == forwardDirection) {
        currentPosition += holes;
    } else {
        currentPosition = holes >= currentPosition ? 0 : currentPosition - holes;
    }
}
