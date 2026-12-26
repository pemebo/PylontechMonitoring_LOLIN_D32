#pragma once
#include <Arduino.h>
#include <vector>

namespace SystemManager {

    // Callbacks for events
    extern std::function<void()> onAPTemporary;
    extern std::function<void()> onWiFiReset;

    void begin();
    void loop();

    // internal functions
    void handleButton();
    void printCpuStats();
    void checkScheduledReboot();

    // CPU load and load values as JSON ("load0","load1","tasks")
    String buildCpuJson();
    // Memory values as JSON ("mem": heap + optional psram)
    String buildMemJson();

    // Trigger events
    void triggerAPTemporary();
    void triggerWiFiReset();
    void triggerFactoryReset();
}