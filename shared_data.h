#pragma once

#include <FreeRTOS.h>
#include <semphr.h>

struct SensorData {
    int temperature;
    int humidity;
};

extern SensorData g_sensorData;
extern SemaphoreHandle_t g_dataMutex;
extern SemaphoreHandle_t g_dataReadySemaphore;