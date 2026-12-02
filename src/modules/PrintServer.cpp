//
// Created by Lucas Nóbrega on 28/11/26.
//

#include "PrintServer.h"
#include <ArduinoJson.h>
#include <LittleFS.h>
#include "config/NetworkConfig.h"

PrintServer::PrintServer(BraillePrinter &printer)
    : server(NetworkConfig::HTTP_PORT), printer(printer) {}

void PrintServer::setup() {
    server.enableCORS(true);

    server.on("/api/print", HTTP_POST, [this] { handlePrint(); });
    server.on("/api/print", HTTP_OPTIONS, [this] { server.send(204); });
    server.on("/api/status", HTTP_GET, [this] { handleStatus(); });
    server.on("/api/servo", [this] { handleServo(); });
    server.on("/api/motor", [this] { handleMotor(); });
    server.on("/api/punch", [this] { handlePunch(); });

    server.serveStatic("/", LittleFS, "/index.html");
    server.serveStatic("/", LittleFS, "/");
    server.onNotFound([this] { handleNotFound(); });

    server.begin();
}

void PrintServer::handleClient() {
    server.handleClient();
}

void PrintServer::handlePrint() {
    if (!server.hasArg("plain")) {
        sendJson(400, false, "Corpo da requisicao vazio");
        return;
    }

    const String &body = server.arg("plain");

    if (body.length() > NetworkConfig::MAX_PAYLOAD_BYTES) {
        sendJson(413, false, "Payload acima do limite suportado");
        return;
    }

    JsonDocument filter;
    filter["braille_unicode"] = true;

    JsonDocument doc;
    const DeserializationError error =
        deserializeJson(doc, body, DeserializationOption::Filter(filter));

    if (error) {
        sendJson(400, false, "JSON invalido");
        return;
    }

    // Esperado ja espelhado no sentido horizontal pelo front: ver o contrato em
    // BraillePrinter.h. O firmware nao aplica nenhuma inversao.
    const char *braille = doc["braille_unicode"];
    if (!braille) {
        sendJson(400, false, "Campo braille_unicode ausente");
        return;
    }

    if (!printer.submitJob(braille)) {
        sendJson(409, false, printer.getStatusMessage());
        return;
    }

    sendJson(200, true, printer.getStatusMessage());
}

void PrintServer::handleStatus() {
    JsonDocument doc;
    doc["ready"] = printer.isReady();
    doc["message"] = printer.getStatusMessage();

    // Geometria da impressora, para o front nao precisar repetir esses numeros.
    // cells_per_line e tambem o pivo do espelhamento horizontal: a celula de
    // indice i tem de ir para (cells_per_line - 1 - i), e nao para o fim do
    // texto da linha, senao linha curta cai na margem errada ao virar a folha.
    doc["cells_per_line"] = PrinterConfig::CELLS_PER_LINE;
    doc["max_lines"] = PrinterConfig::MAX_LINES;

    String payload;
    serializeJson(doc, payload);
    server.send(200, "application/json", payload);
}

void PrintServer::handleServo() {
    if (!server.hasArg("angle")) {
        sendJson(400, false, "Informe o parametro angle (0-180)");
        return;
    }

    const long angle = server.arg("angle").toInt();
    if (angle < 0 || angle > 180) {
        sendJson(400, false, "angle fora da faixa 0-180");
        return;
    }

    if (!printer.moveServo(static_cast<uint8_t>(angle))) {
        sendJson(409, false, "Impressora ocupada");
        return;
    }

    Serial.printf("Servo em %ld graus\n", angle);
    sendJson(200, true, "Servo posicionado");
}

void PrintServer::handlePunch() {
    const long angle = server.hasArg("angle")
                           ? server.arg("angle").toInt()
                           : PrinterConfig::SERVO_PUNCH_ANGLE;
    if (angle < 0 || angle > 180) {
        sendJson(400, false, "angle fora da faixa 0-180");
        return;
    }

    const long holdMs = server.hasArg("ms")
                            ? server.arg("ms").toInt()
                            : PrinterConfig::SERVO_PUNCH_MS;
    if (holdMs < 10 || holdMs > 3000) {
        sendJson(400, false, "ms fora da faixa 10-3000");
        return;
    }

    if (!printer.testPunch(static_cast<uint8_t>(angle), static_cast<uint16_t>(holdMs))) {
        sendJson(409, false, "Impressora ocupada");
        return;
    }

    char result[80];
    snprintf(result, sizeof(result), "pulsao: angulo %ld por %ld ms", angle, holdMs);
    sendJson(200, true, result);
}

void PrintServer::handleMotor() {
    const String axis = server.arg("axis");
    if (axis != "x" && axis != "y") {
        sendJson(400, false, "Use axis=x ou axis=y");
        return;
    }

    const String direction = server.arg("dir");
    if (direction.length() > 0 && direction != "cw" && direction != "ccw") {
        sendJson(400, false, "Use dir=cw ou dir=ccw");
        return;
    }

    const long speed = server.hasArg("speed") ? server.arg("speed").toInt() : 255;
    if (speed < 0 || speed > 255) {
        sendJson(400, false, "speed fora da faixa 0-255");
        return;
    }

    // Minimo baixo de proposito: o avanco de papel opera na casa de 15-20 ms,
    // e a calibracao precisa ser medida nessa escala.
    const long duration = server.hasArg("ms") ? server.arg("ms").toInt() : 800;
    if (duration < 5 || duration > 5000) {
        sendJson(400, false, "ms fora da faixa 5-5000");
        return;
    }

    const long pulses = printer.driveAxis(axis == "x",
                                          direction == "ccw" ? CCW : CW,
                                          static_cast<uint8_t>(speed),
                                          static_cast<uint32_t>(duration));

    if (pulses < 0) {
        sendJson(409, false, "Impressora ocupada");
        return;
    }

    char result[96];
    snprintf(result, sizeof(result), "eixo %s: %ld furo(s) em %ld ms com speed %ld",
             axis.c_str(), pulses, duration, speed);
    sendJson(200, true, result);
}

void PrintServer::handleNotFound() {
    const String uri = server.uri();

    if (uri.indexOf('.', uri.lastIndexOf('/') + 1) != -1) {
        server.send(404, "text/plain", "Nao encontrado");
        return;
    }

    if (LittleFS.exists("/index.html")) {
        File file = LittleFS.open("/index.html", "r");
        server.streamFile(file, "text/html");
        file.close();
        return;
    }

    server.send(404, "text/plain",
                "Editor nao encontrado no LittleFS. Rode: pio run -t uploadfs");
}

void PrintServer::sendJson(int code, bool ok, const char *messageText) {
    JsonDocument doc;
    doc["ok"] = ok;
    doc["message"] = messageText;

    String payload;
    serializeJson(doc, payload);
    server.send(code, "application/json", payload);
}

