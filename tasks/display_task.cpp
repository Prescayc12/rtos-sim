#include <FreeRTOS.h>
#include <task.h>
#include <semphr.h>
#include <stdio.h>

#include "display_task.h"
#include "shared_data.h"

void DisplayTask::taskFunction(void* pvParameters)
{
    for (;;)
    {
#ifdef DEBUG
        printf("[DISPLAY] Waiting on semaphore...\n");
#endif
        xSemaphoreTake(g_displaySemaphore, portMAX_DELAY);
#ifdef DEBUG
        printf("[DISPLAY] Semaphore received, acquiring mutex...\n");
#endif
        xSemaphoreTake(g_dataMutex, portMAX_DELAY);
        float temp = g_sensorData.temperature;
        xSemaphoreGive(g_dataMutex);
#ifdef DEBUG
        printf("[DISPLAY] Mutex released.\n");
#endif
        printf("[DISPLAY] Temperature: %.1f C\n", temp);
    }
}

void DisplayTask::start()
{
    xTaskCreate(taskFunction, "DisplayTask", 256, nullptr, 1, nullptr);
}

DisplayTask g_displayTask;