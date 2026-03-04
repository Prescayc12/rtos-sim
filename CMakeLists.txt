cmake_minimum_required(VERSION 3.15)
project(rtos-sim)

set(CMAKE_CXX_STANDARD 17)

set(FREERTOS_KERNEL_PATH ${CMAKE_CURRENT_SOURCE_DIR}/../FreeRTOS-Kernel)

set(FREERTOS_SOURCES
    ${FREERTOS_KERNEL_PATH}/tasks.c
    ${FREERTOS_KERNEL_PATH}/queue.c
    ${FREERTOS_KERNEL_PATH}/list.c
    ${FREERTOS_KERNEL_PATH}/timers.c
    ${FREERTOS_KERNEL_PATH}/portable/ThirdParty/GCC/Posix/port.c
    ${FREERTOS_KERNEL_PATH}/portable/ThirdParty/GCC/Posix/utils/wait_for_event.c
    ${FREERTOS_KERNEL_PATH}/portable/MemMang/heap_3.c
)

set(PROJECT_SOURCES
    main.cpp
    heater.cpp
    shared_data.cpp
    tasks/sensor_task.cpp
    tasks/monitor_task.cpp
    tasks/display_task.cpp
    tasks/cooler_task.cpp
    tasks/heater_task.cpp
)

include_directories(
    ${FREERTOS_KERNEL_PATH}/include
    ${FREERTOS_KERNEL_PATH}/portable/ThirdParty/GCC/Posix
    ${FREERTOS_KERNEL_PATH}/portable/ThirdParty/GCC/Posix/utils
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks
)

option(ENABLE_DEBUG "Enable debug output" OFF)

if(ENABLE_DEBUG)
    add_compile_definitions(DEBUG)
endif()

add_executable(rtos-sim ${FREERTOS_SOURCES} ${PROJECT_SOURCES})

target_link_libraries(rtos-sim pthread)