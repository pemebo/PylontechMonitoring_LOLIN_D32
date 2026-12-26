#pragma once
#include "api_core.h"
#include "auth.h"
#include "../py_uart.h"
#include "../py_scheduler.h"

extern PyUart py_uart;
extern PyScheduler py_scheduler;

inline void registerConsoleAPI() {

    apiPostAuth("/req", []() {
        String command = server.arg("code");
        command.trim();
        if (command.length() == 0) {
            return apiError(400, F("Command cannot be empty"));
        }

        // Many pages long: it does not fit in the receive buffer, and the rest of
        // the answer would spoil the next queries.
        if (command.startsWith("datalist"))
            return apiError(400, F("datalist is not supported: the answer is too long"));

        py_uart.expectResponse(command);
        py_scheduler.enqueue(command);
        apiText("OK");
    });

    apiGetAuth("/api/lastframe", []() {
        if (!server.hasArg("cmd"))
            return apiText(py_uart.getLastRawFrame());

        // Never wait here: this task also runs MQTT and WiFi
        String response;
        if (py_uart.takeResponse(server.arg("cmd"), response))
            apiText(response);
        else
            server.send(204, "text/plain", "");
    });
}
