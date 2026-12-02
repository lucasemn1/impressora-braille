//
// Created by Lucas Nóbrega on 28/11/26.
//

#ifndef UNTITLED1_PRINTSERVER_H
#define UNTITLED1_PRINTSERVER_H

#include <WebServer.h>
#include "BraillePrinter.h"

class PrintServer {
public:
    explicit PrintServer(BraillePrinter &printer);

    void setup();

    void handleClient();

private:
    WebServer server;
    BraillePrinter &printer;

    void handlePrint();

    void handleStatus();

    void handleServo();

    void handleMotor();

    void handlePunch();

    void handleNotFound();

    void sendJson(int code, bool ok, const char *messageText);
};

#endif //UNTITLED1_PRINTSERVER_H
