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
    server.onNotFound([this] { handleStaticFile(); });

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

    String payload;
    serializeJson(doc, payload);
    server.send(200, "application/json", payload);
}

void PrintServer::handleStaticFile() {
    String path = server.uri();
    if (path.endsWith("/")) path += "index.html";

    if (LittleFS.exists(path)) {
        File file = LittleFS.open(path, "r");
        server.streamFile(file, contentTypeOf(path));
        file.close();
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

String PrintServer::contentTypeOf(const String &path) {
    if (path.endsWith(".html")) return "text/html";
    if (path.endsWith(".js")) return "application/javascript";
    if (path.endsWith(".css")) return "text/css";
    if (path.endsWith(".json")) return "application/json";
    if (path.endsWith(".svg")) return "image/svg+xml";
    if (path.endsWith(".png")) return "image/png";
    if (path.endsWith(".jpg") || path.endsWith(".jpeg")) return "image/jpeg";
    if (path.endsWith(".ico")) return "image/x-icon";
    if (path.endsWith(".woff2")) return "font/woff2";
    return "text/plain";
}
