# Button Blinkey Node

A modular, event-driven LED control system built using **ESP-IDF**, **FreeRTOS**, and **Embedded C**.

The project demonstrates how to structure an embedded application using a layered architecture consisting of hardware drivers, application services, and a central system controller. It uses FreeRTOS queues for inter-task communication and a finite state machine (FSM) to manage LED behavior based on button interactions.

---

## Table of Contents

- [Project Overview](#project-overview)
- [Features](#features)
- [System Behavior](#system-behavior)
- [System Architecture](#system-architecture)
- [Inter-Task Communication](#inter-task-communication)
- [State Machine](#state-machine)
- [Project Structure](#project-structure)
- [Hardware Requirements](#hardware-requirements)
- [Software Requirements](#software-requirements)
- [Configuration](#configuration)
- [Building and Flashing](#building-and-flashing)
- [Challenges Encountered](#challenges-encountered)
- [Lessons Learned](#lessons-learned)
- [Future Improvements](#future-improvements)
- [Conclusion](#conclusion)

---

## Project Overview

Button Blinkey Node is an embedded application that controls an LED through physical button interactions.

The system supports three operating states:

- **IDLE**: LED remains OFF.
- **BLINK_SLOW**: LED blinks at a slow rate.
- **BLINK_FAST**: LED blinks at a faster rate.

Button interactions generate events that are processed by a central system controller. Depending on the current state and the received event, the controller determines the next state and sends the corresponding command to the LED service.

The application is designed with modularity and separation of concerns in mind, allowing hardware drivers and application logic to evolve independently.

---

## Features

- Modular embedded software architecture.
- Separation of hardware drivers and application services.
- FreeRTOS task-based execution (three tasks, none of them busy-waiting).
- Queue-based inter-task communication with clear queue ownership.
- Event-driven application logic.
- Finite State Machine (FSM) implementation.
- Button press duration classification (click and hold).
- Configurable debounce and hold thresholds.
- Independent LED control service whose blink timer is the queue timeout.
- Centralized application initialization in `main`.

---

## System Behavior

The application uses a button connected to **GPIO 0** and an LED connected to **GPIO 2**.

The button is configured as an active-low input using the internal GPIO pull-up resistor.

Button interactions are classified according to their duration:

| Button duration | Classification |
|---|---|
| Less than 50 ms | Ignored (treated as noise) |
| 50–150 ms | Short click |
| 151–799 ms | Ignored |
| 800 ms or longer | Long press (hold) |

The current implementation classifies a button interaction **after the button is released**.

### LED Operating Modes

| Operating mode | LED behavior |
|---|---|
| `IDLE` | LED OFF |
| `BLINK_SLOW` | 1000 ms ON / 1000 ms OFF |
| `BLINK_FAST` | 250 ms ON / 250 ms OFF |

> **Note:** The timing values represent the LED toggle interval, not the complete ON/OFF cycle.

### Interaction Sequence

1. Initially, the LED is OFF.
2. A short click activates slow blinking.
3. A long press changes slow blinking to fast blinking.
4. Another long press stops blinking and returns the system to `IDLE`.
5. A short click while blinking fast returns the system to slow blinking.

---

## System Architecture

The application follows a layered architecture. Each layer uses only the layer directly below it:

```
main                       wires everything together
  └── System layer         decides what happens   (controller, events, states)
        └── Services       own timing, run tasks  (button_service, led_service)
              └── Drivers  talk to the pins       (button_driver, led_driver)
                    └── Hardware
```

`system_events` and `system_states` are plain shared definitions with no dependencies, so any layer may include them.

### 1. Drivers Layer

The drivers layer provides low-level hardware abstraction.

**Button Driver**

- Configures the button GPIO.
- Enables the internal pull-up resistor.
- Reads the physical button state.
- Provides an interface for button initialization and state detection.

**LED Driver**

- Configures the LED GPIO as an output.
- Provides functions to switch the LED ON and OFF.
- Abstracts direct GPIO operations from higher-level components.

### 2. Services Layer

The services layer implements application-level functionality using the hardware drivers.

**Button Service**

- Initializes the button driver.
- Runs a task that monitors button interactions.
- Measures button press duration.
- Classifies interactions into click and hold events.
- Publishes button events through a FreeRTOS queue.

**LED Service**

- Initializes the LED driver.
- Creates an independent LED blinking task.
- Receives LED control commands through a FreeRTOS queue.
- Implements slow blinking, fast blinking, and idle behavior.

### 3. System Layer

The system layer contains the application logic.

**System Controller**

- Receives button events.
- Maintains the current application state.
- Implements the finite state machine.
- Translates button events into LED commands.
- Sends commands to the LED service through a FreeRTOS queue.

**System Events** defines the events and commands exchanged between components.

**System States** defines the operating states of the application.

### 4. Main Application Layer

The `main` component acts as the application's entry point. Its responsibilities include:

- Creating the FreeRTOS communication queues.
- Initializing application services.
- Passing queue handles to the respective components.
- Starting the application execution.

### Runtime Flow

Events travel up from the hardware, and commands travel down to it.

```mermaid
flowchart LR
    B[Push button] --> BD[button_driver]
    BD --> BS[button_service task]
    BS -- button_event_queue --> SC[system_controller task]
    SC -- button_event_to_led_queue --> LS[led_service task]
    LS --> LD[led_driver]
    LD --> L[LED]
```

### Tasks

| Task | Stack | Priority | Blocks on | Responsibility |
|---|---|---|---|---|
| `button_service_task` | 2048 | 5 | `vTaskDelay(10 ms)` | measures press duration, posts click or hold |
| `system_controller_task` | 3072 | 5 | `xQueueReceive` on the button queue | runs the FSM, sends LED commands |
| `led_blink_task` | 2048 | 5 | `xQueueReceive` on the LED queue, with a timeout | the timeout is the blink timer |

Every task blocks on each pass through its loop, so the idle task always gets CPU time and the task watchdog stays quiet.

---

## Inter-Task Communication

The application uses two FreeRTOS queues.

### Button Event Queue

`button_event_queue`

Communication: **Button Service → System Controller**

Carries the following events:

- `SYSTEM_EVENT_BUTTON_CLICKED`
- `SYSTEM_EVENT_BUTTON_HELD`

### LED Command Queue

`button_event_to_led_queue`

Communication: **System Controller → LED Service**

Carries the following commands:

- `SYSTEM_EVENT_CLICKED_TO_SLOW`
- `SYSTEM_EVENT_HELD_TO_FAST`
- `SYSTEM_EVENT_HELD_TO_IDLE`

Both queues are created in `main.c` and passed to their respective components during initialization. This establishes clear queue ownership (one creator per queue, the same handle given to both ends) and avoids global queue dependencies.

---

## State Machine

The system controller implements a finite state machine with three states.

### State Definitions

| State | Description |
|---|---|
| `SYSTEM_STATE_IDLE` | LED is OFF |
| `SYSTEM_STATE_BLINK_SLOW` | LED blinks slowly |
| `SYSTEM_STATE_BLINK_FAST` | LED blinks quickly |

### State Transition Table

| Current state | Input event | Next state | Action |
|---|---|---|---|
| `IDLE` | `BUTTON_CLICKED` | `BLINK_SLOW` | Start slow blinking |
| `IDLE` | `BUTTON_HELD` | `IDLE` | No action |
| `BLINK_SLOW` | `BUTTON_CLICKED` | `BLINK_SLOW` | No action |
| `BLINK_SLOW` | `BUTTON_HELD` | `BLINK_FAST` | Start fast blinking |
| `BLINK_FAST` | `BUTTON_CLICKED` | `BLINK_SLOW` | Switch to slow blinking |
| `BLINK_FAST` | `BUTTON_HELD` | `IDLE` | Stop blinking |

### State Machine Diagram

```mermaid
stateDiagram-v2
    [*] --> IDLE

    IDLE --> BLINK_SLOW: BUTTON_CLICKED
    BLINK_SLOW --> BLINK_FAST: BUTTON_HELD
    BLINK_FAST --> IDLE: BUTTON_HELD
    BLINK_FAST --> BLINK_SLOW: BUTTON_CLICKED
```

The controller processes events sequentially from its queue, so state transitions are handled in a predictable order.

---

## Project Structure

```text
Button_blinkey_node/
│
├── CMakeLists.txt                     # EXTRA_COMPONENT_DIRS is set here
│
├── components/
│   │
│   ├── drivers/
│   │   ├── actuators/
│   │   │   └── led_driver/
│   │   │       ├── CMakeLists.txt
│   │   │       ├── led_driver.c
│   │   │       └── include/
│   │   │           └── led_driver.h
│   │   │
│   │   └── sensors/
│   │       └── button_driver/
│   │           ├── CMakeLists.txt
│   │           ├── button_driver.c
│   │           └── include/
│   │               └── button_driver.h
│   │
│   ├── services/
│   │   ├── button_service/
│   │   │   ├── CMakeLists.txt
│   │   │   ├── button_service.c
│   │   │   ├── button_service_config.h
│   │   │   └── include/
│   │   │       └── button_service.h
│   │   │
│   │   └── led_service/
│   │       ├── CMakeLists.txt
│   │       ├── led_service.c
│   │       ├── led_service_config.h
│   │       └── include/
│   │           └── led_service.h
│   │
│   └── system/
│       ├── system_controller/
│       │   ├── CMakeLists.txt
│       │   ├── system_controller.c
│       │   ├── system_controller_config.h
│       │   └── include/
│       │       └── system_controller.h
│       │
│       ├── system_events/
│       │   ├── CMakeLists.txt
│       │   └── include/
│       │       └── system_events.h
│       │
│       └── system_states/
│           ├── CMakeLists.txt
│           └── include/
│               └── system_states.h
│
└── main/
    ├── CMakeLists.txt
    └── main.c
```

Every component folder has its own `CMakeLists.txt` that calls `idf_component_register(...)`. The grouping folders (`drivers/`, `services/`, `system/`, `actuators/`, `sensors/`) have none. The root `CMakeLists.txt` lists them so that ESP-IDF finds the components inside:

```cmake
set(EXTRA_COMPONENT_DIRS
    components/drivers/actuators
    components/drivers/sensors
    components/services
    components/system)
```

---

## Hardware Requirements

| Component | Connection | Description |
|---|---|---|
| ESP32 development board | — | Main microcontroller |
| Push button | GPIO 0 to GND | User input |
| LED | GPIO 2 | Visual output |
| Resistor (about 330 Ω) | in series with the LED | LED current limiting |
| Jumper wires | — | Circuit connections |
| Breadboard | — | Prototyping |

Hardware considerations:

- The button uses an active-low configuration with the ESP32 internal pull-up resistor.
- The LED GPIO is configured as an output and is active high.
- GPIO 0 and GPIO 2 are **strapping pins** on classic ESP32 devices. Do not hold the button while resetting the board, because that puts the chip into download mode. Verify the development board's boot requirements and external circuitry before using these pins.

---

## Software Requirements

- ESP-IDF development framework (developed with **v5.4.3**).
- CMake.
- Ninja build system.
- Python environment configured by ESP-IDF.
- ESP-IDF-compatible ESP32 development board.
- Serial terminal for monitoring application logs.

---

## Configuration

Application parameters are defined in the respective configuration headers.

### Button Service Configuration

File: `button_service_config.h`

```c
#define c_BUTTON_PIN 0

#define c_BUTTON_HOLD_TIME_ms 800
#define c_BUTTON_CLICK_TIME_ms 150
#define c_BUTTON_DEBOUNCE_TIME_ms 50

#define TASK_SIZE 2048
#define TASK_PRIORITY_LEVEL 5
```

### LED Service Configuration

File: `led_service_config.h`

```c
#define c_LED_PIN 2

#define LED_TASK_STACK 2048
#define LED_TASK_PRIORITY 5
```

### System Controller Configuration

File: `system_controller_config.h`

```c
#define CONTROLLER_TASK_STACK 3072
```

The controller task priority (5) is set where the task is created, in `system_controller.c`.

These parameters can be modified to accommodate different hardware configurations and application requirements.

---

## Building and Flashing

Make sure ESP-IDF is installed and its environment has been configured (`. $IDF_PATH/export.sh`).

### 1. Navigate to the project directory

```bash
cd Button_blinkey_node
```

### 2. Set the target

The target must match your board. For a classic ESP32:

```bash
idf.py set-target esp32
```

Select the appropriate target (for example `esp32s3`) if using another ESP32 variant.

### 3. Configure the project (optional)

```bash
idf.py menuconfig
```

### 4. Build the application

```bash
idf.py build
```

### 5. Flash the firmware

Replace `PORT` with the serial port of your development board (for example `/dev/ttyUSB0`).

```bash
idf.py -p PORT flash
```

### 6. Monitor serial output

```bash
idf.py -p PORT monitor
```

Alternatively, flash and monitor together:

```bash
idf.py -p PORT flash monitor
```

Example of the log after one short click:

```text
I (...) BUTTON_SERVICE: Event posted to queue: 0
I (...) SYSTEM_CONTROLLER: Event sent to LED service queue: 2
I (...) LED_SERVICE: Led On
I (...) LED_SERVICE: Led Off
```

---

## Challenges Encountered

During development, several challenges emerged while implementing the modular architecture and integrating the different FreeRTOS tasks.

### 1. Organizing the ESP-IDF Component Tree

**Problem:** The project was moved from an Arduino/PlatformIO layout with nested `lib/` folders. ESP-IDF only discovers components that are direct children of `components/`, so the nested folders were ignored. In addition, a component's name is its **folder name**, so a `button/` folder could not satisfy `REQUIRES button_driver`.

**Solution:** The parent folders were listed in `EXTRA_COMPONENT_DIRS`, every component received its own `CMakeLists.txt`, and folder names were aligned with the names used in `REQUIRES`.

### 2. Managing Component Dependencies

**Problem:** As the project grew, drivers, services, and system components needed to communicate with one another. Incorrect dependency declarations introduced circular dependencies (the event definitions depended on the services that use them).

**Solution:** Component dependencies were reviewed and simplified. Shared definitions, such as system events and states, were separated into lightweight components without dependencies on application services. `REQUIRES` is used only when a public header includes another component, and `PRIV_REQUIRES` otherwise.

### 3. FreeRTOS Queue Ownership and Communication

**Problem:** Initially, queue handles were accessed through global variables and `extern` declarations. This made it unclear which component created each queue. It also caused a bug where the controller and the LED service ended up with **two different queues**, because a `static` variable in one file shadowed a global with the same name. The controller sent commands that nobody received.

**Solution:** Queue creation was moved to the main application layer. Queue handles are now passed to the respective components through their initialization functions, so each queue has exactly one creator and both ends share the same handle.

### 4. Button Press and Hold Detection

**Problem:** An initial implementation used separate functions for click and hold detection. Both functions waited for the same physical release, so the first one consumed the whole press before the second could evaluate it. Hold events were never detected.

**Solution:** Button monitoring was consolidated into a single task that measures the press duration once and classifies the interaction. Configurable debounce, click, and hold thresholds were introduced. Further improvements to stable press and release validation remain possible.

### 5. Task Watchdog Triggered by a Busy Loop

**Problem:** The system reset itself a few seconds after boot with a task watchdog message. The button task contained a loop that returned immediately when the button was not pressed, so it never blocked. A task at priority 5 that never blocks starves the idle task, which the watchdog monitors.

**Solution:** Every pass through each task loop now reaches a blocking call (`vTaskDelay` or a queue wait with a timeout). The watchdog message itself names the starved idle task and, often, the task that was running instead, which is how the culprit was found.

### 6. Synchronizing Task Initialization

**Problem:** The application contains multiple independently executing FreeRTOS tasks. The LED task was created before the queue it waits on existed, so it received a NULL queue handle and the system crashed at boot.

**Solution:** The initialization sequence was reorganized so that communication resources are created before the tasks that use them. The queues are created in `main`, and consumers are initialized before producers where possible.

### 7. Blinking Without Blocking the Task

**Problem:** The first LED task waited for a command, ran one ON/OFF cycle with `vTaskDelay`, and went back to waiting. The LED blinked only once per command, and new commands were ignored while the task slept.

**Solution:** The queue receive timeout is used as the blink timer. While blinking, the timeout is the half period, and a timeout means "toggle the LED". When idle, the timeout is `portMAX_DELAY`. A new command is therefore handled immediately, and a single blocking call serves both purposes.

### 8. Designing the Finite State Machine

**Problem:** The same button event can have different meanings depending on whether the system is idle, blinking slowly, or blinking quickly.

**Solution:** A central system controller was introduced to maintain the application state and translate button events into LED commands. This avoids distributing state-transition logic across multiple services, and the controller contains no waiting code of its own.

### 9. Separating Hardware Control from Application Logic

**Problem:** GPIO operations placed directly inside application-level logic would make the services dependent on specific hardware.

**Solution:** Dedicated button and LED drivers were introduced. The services interact with driver interfaces instead of managing hardware configuration directly.

### 10. Mixing `bool` and `esp_err_t` Return Values

**Problem:** A function returning `bool` was compared against `ESP_OK`. Because `ESP_OK` is `0`, the condition was true when the button was **not** pressed, and the log reported a hold on a plain tap.

**Solution:** The two conventions are kept apart. Functions that can fail return `esp_err_t` and are compared with `ESP_OK`. Functions that answer a yes/no question return `bool` and are tested directly.

### 11. Reading Build Errors

**Problem:** Two confusing errors cost time. A linker error (`undefined reference`) came from an `extern` variable that was declared but never defined. A compile error (`expected '=', ',', ';' ...`) pointed at a perfectly valid line, while the real mistake was a missing semicolon on the line above.

**Solution:** Avoid `extern` for shared state. When an error points at a line that looks correct, read the previous statement. The compiler reports where it noticed the problem, not necessarily where it started.

### 12. Editor Errors That Were Not Build Errors

**Problem:** VS Code showed red squiggles even though the project built successfully, because IntelliSense did not know the ESP-IDF include paths.

**Solution:** The editor was pointed at `build/compile_commands.json`, which lists the exact compiler flags for every source file.

---

## Lessons Learned

Working on this project provided practical experience with several embedded software engineering concepts:

- **Modular architecture:** Separating drivers, services, and system logic improves maintainability.
- **FreeRTOS queues:** Queue handles must refer to the same queue instance on both the producer and consumer sides, and each queue should have one creator.
- **Dependency injection:** Passing resources through initialization functions reduces global coupling.
- **Task design:** Every task loop must block somewhere. A task that never blocks starves the idle task and triggers the watchdog.
- **Task synchronization:** Initialization order matters when multiple tasks depend on shared resources.
- **Finite State Machines:** Centralized state management makes event-driven applications easier to reason about.
- **Events, not levels:** Deciding on press and release edges is more reliable than asking "is it down right now?".
- **Button debouncing:** Mechanical inputs require stable-state validation to avoid false detections.
- **Return conventions:** Keep `esp_err_t` and `bool` apart, and never compare one against the other's constants.
- **Component-based development:** ESP-IDF components provide a useful structure for reusable embedded software.
- **Error handling:** Checking queue creation, GPIO configuration, task creation, and function arguments is essential for reliable initialization.

---

## Future Improvements

Some potential enhancements include:

- Replace polling-based button detection with GPIO interrupts and task notifications.
- Implement more robust press and release debouncing (a sample counter instead of a duration filter).
- Report a click for any press shorter than the hold time, instead of ignoring presses of 151–799 ms.
- Support immediate long-press detection without waiting for button release.
- Replace `portMAX_DELAY` in queue sends with short timeouts so a stalled consumer cannot block a producer forever.
- Remove the unused blocking helpers `button_service_is_pressed()` and `button_service_is_held()`.
- Make headers self-contained (include FreeRTOS where `QueueHandle_t` is used) and declare empty parameter lists as `(void)`.
- Give each service its own message type (for example `button_evt_t` and `led_cmd_t`) so that services no longer depend on the shared event enum and can be reused in other projects.
- Make the task functions `static` instead of exporting them from headers.
- Introduce a dedicated application initialization module.
- Improve task stack sizing using FreeRTOS stack high-water-mark monitoring.
- Add unit tests for the system controller and state transitions.
- Introduce a more generic event architecture to support additional sensors and actuators.
- Add configurable LED blinking patterns.
- Implement runtime error recovery for failed component initialization.

---

## Conclusion

Button Blinkey Node is a practical demonstration of modular embedded application development using ESP-IDF and FreeRTOS.

Beyond controlling an LED, the project explores how hardware abstraction, application services, task synchronization, queue-based communication, and finite state machines can work together in a structured embedded system.

The architecture provides a foundation for extending the application with additional sensors, actuators, and more complex event-driven behavior.

**Technologies:** Embedded C | ESP-IDF | FreeRTOS | CMake | GPIO | Event-Driven Architecture | Finite State Machines

*Developed as an embedded systems learning project.*