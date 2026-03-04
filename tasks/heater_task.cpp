#include <FreeRTOS.h>
#include <task.h>

#include "heater_task.h"
#include "heater.h"

static void heaterTask(void* pvParameters)
{
    for (;;)
    {
        g_heater.update();
        vTaskDelay(pdMS_TO_TICKS(1500));
    }
}

void createHeaterTask()
{
    xTaskCreate(heaterTask, "HeaterTask", 256, nullptr, 1, nullptr);
}