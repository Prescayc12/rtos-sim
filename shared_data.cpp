#include "shared_data.h"

SensorData g_sensorData = { 0.0f };
SemaphoreHandle_t g_dataMutex = nullptr;
SemaphoreHandle_t g_displaySemaphore = nullptr;
SemaphoreHandle_t g_coolerSemaphore = nullptr;