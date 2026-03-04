#include <FreeRTOS.h>
#include <task.h>
#include <semphr.h>

#include "shared_data.h"
#include "heater.h"
#include "heater_task.h"
#include "cooler_task.h"
#include "sensor_task.h"
#include "monitor_task.h"
#include "display_task.h"

int main(void)
{
    g_dataMutex = xSemaphoreCreateMutex();
    g_displaySemaphore = xSemaphoreCreateBinary();
    g_coolerSemaphore = xSemaphoreCreateBinary();

    createHeaterTask();
    g_sensorTask.start();
    createMonitorTask();
    g_displayTask.start();
    createCoolerTask();

    vTaskStartScheduler();

    for (;;);
    return 0;
}