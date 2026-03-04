#include <FreeRTOS.h>
#include <task.h>
#include <semphr.h>
#include <stdio.h>

#include "cooler_task.h"
#include "heater.h"
#include "shared_data.h"

#define COOLING_DURATION_MS 5000

static void coolerTask(void* pvParameters)
{
    for (;;)
    {
#ifdef DEBUG
        printf("[COOLER] Waiting on semaphore...\n");
#endif
        xSemaphoreTake(g_coolerSemaphore, portMAX_DELAY);
#ifdef DEBUG
        printf("[COOLER] Semaphore received, cooling started.\n");
#endif
        g_heater.setCooling(true);
        vTaskDelay(pdMS_TO_TICKS(COOLING_DURATION_MS));
        g_heater.setCooling(false);
#ifdef DEBUG
        printf("[COOLER] Cooling complete.\n");
#endif
    }
}

void createCoolerTask()
{
    xTaskCreate(coolerTask, "CoolerTask", 256, nullptr, 1, nullptr);
}