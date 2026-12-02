#include <Arduino.h>
#include <LittleFS.h>
#include <WiFi.h>

#include "config/NetworkConfig.h"
#include "config/PrinterConfig.h"
#include "enums/Pin.h"
#include "modules/Axis.h"
#include "modules/BraillePrinter.h"
#include "modules/DcMotor.h"
#include "modules/OpticalEncoder.h"
#include "modules/PrintServer.h"
#include "modules/ServoMotor.h"

DcMotor xMotor(Pin::X_MOTOR_ENA, Pin::X_MOTOR_IN1, Pin::X_MOTOR_IN2);
DcMotor yMotor(Pin::Y_MOTOR_ENB, Pin::Y_MOTOR_IN3, Pin::Y_MOTOR_IN4);

OpticalEncoder xEncoder(Pin::X_ENCODER);
OpticalEncoder yEncoder(Pin::Y_ENCODER);

ServoMotor punch(Pin::SERVO);

Axis xAxis(xMotor, xEncoder, PrinterConfig::X_SPEED, PrinterConfig::X_HOMING_SPEED,
           PrinterConfig::X_FORWARD);
Axis yAxis(yMotor, yEncoder, PrinterConfig::Y_SPEED, PrinterConfig::Y_SPEED,
           PrinterConfig::Y_FORWARD);

BraillePrinter printer(xAxis, yAxis, punch);
PrintServer server(printer);

static void startNetwork() {
    if (NetworkConfig::USE_ACCESS_POINT) {
        WiFi.mode(WIFI_AP);
        WiFi.softAP(NetworkConfig::AP_SSID, NetworkConfig::AP_PASSWORD);
        Serial.print("Rede: ");
        Serial.println(NetworkConfig::AP_SSID);
        Serial.print("Editor em http://");
        Serial.println(WiFi.softAPIP());
        return;
    }

    WiFi.mode(WIFI_STA);
    WiFi.begin(NetworkConfig::STA_SSID, NetworkConfig::STA_PASSWORD);

    const uint32_t startedAt = millis();
    while (WiFi.status() != WL_CONNECTED &&
           millis() - startedAt < NetworkConfig::STA_TIMEOUT_MS) {
        delay(250);
    }

    if (WiFi.status() == WL_CONNECTED) {
        Serial.print("Editor em http://");
        Serial.println(WiFi.localIP());
    } else {
        Serial.println("Nao foi possivel conectar ao WiFi");
    }
}

static void listFiles(File dir) {
    for (File entry = dir.openNextFile(); entry; entry = dir.openNextFile()) {
        if (entry.isDirectory()) {
            listFiles(entry);
        } else {
            Serial.printf("  %s (%u bytes)\n", entry.path(), entry.size());
        }
    }
}

static void printTask(void *) {
    // Calibra aqui, e nao no setup(), para o editor ja estar no ar enquanto o
    // carrinho varre a fita.
    printer.calibrate();

    for (;;) {
        printer.processPendingJob();
        delay(50);
    }
}

void setup() {
    Serial.begin(115200);
    delay(200);

    printer.setup();

    if (!LittleFS.begin(true)) {
        Serial.println("LittleFS indisponivel; a API continua funcionando");
    } else {
        Serial.println("Arquivos no LittleFS:");
        File root = LittleFS.open("/");
        listFiles(root);
    }

    startNetwork();
    server.setup();

    xTaskCreatePinnedToCore(printTask, "print", 4096, nullptr, 1, nullptr, 1);

    Serial.printf("Pinos: servo=%u encX=%u encY=%u\n",
                  gpio(Pin::SERVO), gpio(Pin::X_ENCODER), gpio(Pin::Y_ENCODER));
    Serial.printf("Pronta. %u celulas por linha.\n", PrinterConfig::CELLS_PER_LINE);
}

void loop() {
    server.handleClient();
    delay(2);
}
