#pragma once

class SensorTask {
public:
    void start();
private:
    static void taskFunction(void* pvParameters);
};

extern SensorTask g_sensorTask;