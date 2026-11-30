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

    void handleStaticFile();

    void sendJson(int code, bool ok, const char *messageText);

    static String contentTypeOf(const String &path);
};

#endif //UNTITLED1_PRINTSERVER_H
