# FreeRTOS Thermal Management Simulation

A simulated embedded thermal management system built with FreeRTOS on Linux (POSIX port), written in C++17. This project demonstrates correct and realistic usage of core RTOS primitives — tasks, mutexes, and binary semaphores — in a system that models real embedded use cases found in hardware thermal management.

---

## Overview

The system simulates a device that generates heat over time. A sensor reads the temperature, a monitor evaluates it, a display shows it, and a cooler activates when a threshold is exceeded. Each component runs as an independent FreeRTOS task, and all inter-task coordination is handled explicitly through mutexes and semaphores.

The goal of this project is not realism for its own sake, but to provide a clear, traceable demonstration of when and why each primitive is used — and the meaningful difference between them.

---

## Project Structure

```
rtos-sim/
├── main.cpp                  # Entry point, initializes primitives and starts tasks
├── CMakeLists.txt            # Build configuration
├── FreeRTOSConfig.h          # FreeRTOS kernel configuration
├── shared_data.h/.cpp        # Shared data structures and global primitive handles
├── heater.h/.cpp             # Heater class simulating a hardware thermal source
└── tasks/
    ├── heater_task.cpp/.h    # Drives the heater on a fixed timer
    ├── sensor_task.cpp/.h    # Reads heater temperature into shared buffer
    ├── monitor_task.cpp/.h   # Detects changes and threshold crossings
    ├── display_task.cpp/.h   # Displays temperature when signaled
    └── cooler_task.cpp/.h    # Activates cooling when signaled by monitor
```

---

## Task Architecture

### Heater Task
Calls `heater.update()` every 1500ms, incrementing or decrementing the simulated temperature depending on whether cooling mode is active. This task represents the hardware itself — it runs unconditionally on a fixed schedule and does not interact with any RTOS primitives directly.

### Sensor Task
Reads the current temperature from the heater, then acquires the mutex to write the value into the shared `SensorData` buffer. Once written, it releases the mutex. The sensor's only job is to read and report — it makes no decisions.

### Monitor Task
Runs every 500ms. Acquires the mutex to read the shared temperature, then releases it. Compares the current value to the last known value — if it has changed, gives the display semaphore to wake the display task. If the temperature has crossed the configured threshold and the cooler is not already running, gives the cooler semaphore. Tracks a local `cooling` flag to prevent duplicate triggers.

### Display Task
Blocks indefinitely on the display semaphore. When signaled by the monitor, acquires the mutex, reads the current temperature, releases the mutex, and prints the value to stdout. Returns to blocking immediately after.

### Cooler Task
Blocks indefinitely on the cooler semaphore. When signaled by the monitor, activates cooling mode on the heater, waits for the configured cooling duration (5 seconds), then deactivates cooling and returns to blocking.

---

## RTOS Primitives

### Mutex — `g_dataMutex`

The mutex protects `g_sensorData`, the shared buffer that the sensor task writes to and both the monitor and display tasks read from. Without it, a read could occur mid-write, producing corrupt data.

The mutex is the correct primitive here because **ownership matters** — the task that acquires it must be the one to release it. FreeRTOS mutexes also support priority inheritance, meaning if a low-priority task holds the mutex while a high-priority task is waiting, the low-priority task temporarily inherits the higher priority to complete its critical section faster. This prevents priority inversion, a class of bug that can cause high-priority tasks to be indefinitely delayed by lower-priority ones.

### Binary Semaphore — `g_displaySemaphore`

Signals the display task that the temperature has changed and a new value is ready to show. The monitor gives it; the display takes it. Ownership is irrelevant here — this is purely event signaling.

### Binary Semaphore — `g_coolerSemaphore`

Signals the cooler task that the temperature threshold has been exceeded. Same pattern — the monitor gives it, the cooler takes it. The cooler has no knowledge of temperature logic; it simply waits to be told to act.

### Why Not Use a Mutex for Signaling?

A mutex could not be used in place of these semaphores because a mutex must be released by the same task that acquired it. The display and cooler tasks are the receivers of the signal, not the senders — using a mutex would break the ownership model and produce undefined behavior. Semaphores have no ownership requirement, making them the correct tool for producer-consumer signaling.

---

## Dependencies

- [FreeRTOS Kernel](https://github.com/FreeRTOS/FreeRTOS-Kernel) — must be cloned as a sibling directory to `rtos-sim/`
- `cmake` >= 3.15
- `g++` with C++17 support
- `pthread`

Install dependencies on Ubuntu/Debian:
```bash
sudo apt install git cmake g++
```

Clone the FreeRTOS kernel:
```bash
# From the parent directory of rtos-sim/
git clone https://github.com/FreeRTOS/FreeRTOS-Kernel.git
```

Your directory structure should look like:
```
parent/
├── FreeRTOS-Kernel/
└── rtos-sim/
```

---

## Building

```bash
cd rtos-sim
mkdir build && cd build

# Standard build
cmake .. && make

# Build with debug output (traces all mutex and semaphore operations)
cmake .. -DENABLE_DEBUG=ON && make
```

Run the simulation:
```bash
./rtos-sim
```

---

## Debug Output

When built with `-DENABLE_DEBUG=ON`, the simulation prints a full trace of every mutex acquisition/release and semaphore give/take across all tasks. This allows you to verify:

- No two tasks ever hold the mutex simultaneously
- The display only wakes when the temperature value actually changes
- The cooler only triggers once per threshold crossing, not on every monitor cycle
- The cooler returns to a blocked state after each cooling cycle

Example output at threshold crossing:
```
[SENSOR] Acquiring mutex...
[SENSOR] Mutex acquired, writing data.
[SENSOR] Mutex released.
[MONITOR] Acquiring mutex...
[MONITOR] Mutex released. Current temp: 35.0 C
[MONITOR] Temperature changed, signaling display.
[MONITOR] Threshold exceeded! Triggering cooler.
[DISPLAY] Semaphore received, acquiring mutex...
[DISPLAY] Mutex released.
[DISPLAY] Temperature: 35.0 C
[COOLER] Semaphore received, cooling started.
...
[COOLER] Cooling complete.
[COOLER] Waiting on semaphore...
```

---

## Configuration

Key parameters can be tuned directly in source:

| Parameter | Location | Default | Description |
|---|---|---|---|
| `TEMP_THRESHOLD` | `monitor_task.cpp` | `30.0f` | Temperature (°C) that triggers cooling |
| `COOLING_DURATION_MS` | `cooler_task.cpp` | `5000` | How long cooling runs in milliseconds |
| Heater increment rate | `heater.cpp` | `0.5f` | Degrees per heater update |
| Heater decrement rate | `heater.cpp` | `1.0f` | Degrees per update while cooling |
| Heater update interval | `heater_task.cpp` | `1500ms` | How often the heater ticks |
| Monitor interval | `monitor_task.cpp` | `500ms` | How often the monitor checks temperature |

---

## Future Improvements

- **Hardware register simulation** — rather than calling class methods directly, the heater could expose a memory-mapped register interface simulated via a struct and volatile pointers, more closely matching how a real embedded driver reads sensor data
- **Interrupt-driven sensor updates** — on real hardware the sensor task would typically be triggered by a hardware interrupt rather than a software timer, using FreeRTOS `xSemaphoreGiveFromISR()` from an ISR context
- **Counting semaphore for multi-zone cooling** — extending the system to multiple thermal zones would be a natural demonstration of counting semaphores, where the cooler manages a fixed number of cooling channels
- **FreeRTOS queues** — replacing the shared buffer and mutex with a FreeRTOS queue would be idiomatic for a producer-consumer pattern of this kind and would eliminate the need for explicit mutex management in the sensor and monitor tasks
