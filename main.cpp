#include <FreeRTOS.h>
#include <task.h>

#include "sensor_task.h"
#include "logger_task.h"
#include "display_task.h"

int main(void)
{
    createSensorTask();
    createLoggerTask();
    createDisplayTask();

    vTaskStartScheduler();

    // Should never reach here
    for (;;);
    return 0;
}