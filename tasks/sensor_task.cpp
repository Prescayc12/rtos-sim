#include <FreeRTOS.h>
#include <task.h>
#include <semphr.h>
#include <stdio.h>

#include "sensor_task.h"
#include "heater.h"
#include "shared_data.h"

void SensorTask::taskFunction(void* pvParameters)
{
    for (;;)
    {
        float temp = g_heater.getTemperature();

#ifdef DEBUG
        printf("[SENSOR] Acquiring mutex...\n");
#endif
        xSemaphoreTake(g_dataMutex, portMAX_DELAY);
#ifdef DEBUG
        printf("[SENSOR] Mutex acquired, writing data.\n");
#endif
        g_sensorData.temperature = temp;
        xSemaphoreGive(g_dataMutex);
#ifdef DEBUG
        printf("[SENSOR] Mutex released.\n");
#endif

        vTaskDelay(pdMS_TO_TICKS(1500));
    }
}

void SensorTask::start()
{
    xTaskCreate(taskFunction, "SensorTask", 256, nullptr, 1, nullptr);
}

SensorTask g_sensorTask;