#pragma once

class DisplayTask {
public:
    void start();
private:
    static void taskFunction(void* pvParameters);
};

extern DisplayTask g_displayTask;