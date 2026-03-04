#include <FreeRTOS.h>
#include <task.h>
#include <semphr.h>
#include <stdio.h>

#include "monitor_task.h"
#include "shared_data.h"

#define TEMP_THRESHOLD 30.0f

static void monitorTask(void* pvParameters)
{
    float lastTemperature = 0.0f;
    bool cooling = false;

    for (;;)
    {
#ifdef DEBUG
        printf("[MONITOR] Acquiring mutex...\n");
#endif
        xSemaphoreTake(g_dataMutex, portMAX_DELAY);
        float currentTemp = g_sensorData.temperature;
        xSemaphoreGive(g_dataMutex);
#ifdef DEBUG
        printf("[MONITOR] Mutex released. Current temp: %.1f C\n", currentTemp);
#endif

        if (currentTemp != lastTemperature)
        {
#ifdef DEBUG
            printf("[MONITOR] Temperature changed, signaling display.\n");
#endif
            xSemaphoreGive(g_displaySemaphore);
            lastTemperature = currentTemp;
        }

        if (currentTemp >= TEMP_THRESHOLD && !cooling)
        {
#ifdef DEBUG
            printf("[MONITOR] Threshold exceeded! Triggering cooler.\n");
#endif
            xSemaphoreGive(g_coolerSemaphore);
            cooling = true;
        }
        else if (currentTemp < TEMP_THRESHOLD)
        {
            cooling = false;
        }

        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void createMonitorTask()
{
    xTaskCreate(monitorTask, "MonitorTask", 256, nullptr, 1, nullptr);
}