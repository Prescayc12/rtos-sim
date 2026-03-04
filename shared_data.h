#pragma once

#include <FreeRTOS.h>
#include <semphr.h>

struct SensorData {
    float temperature;
};

extern SensorData g_sensorData;
extern SemaphoreHandle_t g_dataMutex;
extern SemaphoreHandle_t g_displaySemaphore;
extern SemaphoreHandle_t g_coolerSemaphore;