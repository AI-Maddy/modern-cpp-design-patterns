# :material-run: RTOS Task Pattern

<div class="grid cards" markdown>
- :material-lightbulb-on: **Intuition** — Structure each independent activity as its own RTOS task with a private stack and priority so the scheduler can guarantee each gets CPU time.
- :material-vector-polyline: **Structure** — Task states: Created → Ready → Running → Blocked → Suspended; scheduler dispatches based on priority and blocking state.
- :material-alert: **Pitfall** — Stack overflow is the silent killer of RTOS systems — always size stacks generously and enable stack overflow detection.
- :material-check-circle: **Use When** — The application has independent activities with different timing requirements that need RTOS-managed concurrency and response time guarantees.
</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    An RTOS task is an independent execution context with its own stack, priority, and activation mechanism. The RTOS scheduler multiplexes the CPU across all ready tasks based on priority (preemptive) or cooperative scheduling. Tasks communicate via queues, semaphores, and mutexes. Each task embodies a single responsibility with a defined period or event-driven activation, making timing analysis tractable.

!!! success "Embedded Context"
    In an automotive ECU: a `SensorTask` runs at 10 ms sampling ADC channels, a `ControlTask` runs at 5 ms computing PID setpoints, a `CommTask` runs at 1 ms processing CAN messages, and a `DiagTask` runs at 100 ms logging DTCs. In a medical ventilator: a `BreathControlTask` runs at 1 ms executing the flow control algorithm, a `AlarmTask` monitors limits at 10 ms, and a `UITask` updates the display at 100 ms. The RTOS scheduler ensures the high-priority breath task preempts all others within microseconds of its activation.

## :material-vector-polyline: Structure

```mermaid
flowchart TD
    A[xTaskCreate / xTaskCreateStatic] --> B[Created]
    B --> C[Ready - waiting for CPU]
    C --> D{Scheduler dispatches}
    D --> E[Running - on CPU]
    E --> F{Blocking call - xQueueReceive, vTaskDelay, etc.}
    F -->|blocks| G[Blocked - waiting for event]
    G -->|event occurs| C
    E --> H{vTaskSuspend called}
    H --> I[Suspended - removed from scheduling]
    I -->|vTaskResume| C
    E --> J{vTaskDelete called}
    J --> K[Deleted]
```

## :material-book-open-variant: Pattern Analysis

### What This Pattern Does
The `TaskContract` class implements the RTOS Task Pattern baseline, enforcing the task lifecycle contract: the task must be initialized (resources allocated, task registered with scheduler) before its step function can execute. `step("tick")` models a completed task iteration (incrementing `processed`), `step("fault")` models a failed or deadline-overrun iteration (incrementing `faults`), and the pre-initialization guard returning `-1` enforces that no task body can execute before the task is registered with the RTOS.

### What to Test & How
- Task start: call `initialize()` and verify it returns `true`.
- Completed iteration: `step("tick")` increments only `processed()`.
- Failed/overrun iteration: `step("fault")` increments only `faults()`.
- Accumulation: apply `{"tick","tick","fault","tick"}` and assert `processed()==3`, `faults()==1`, return `==2`.
- Pre-init guard: `step("tick")` before `initialize()` returns `-1` with counters at `0`.
- Unknown event: `step("suspend")` leaves both counters at `0` and returns `0`.
- Console output: verify `[RTOS_TASK_PATTERN] processed=3 faults=1`.

### How the Test Cases Were Developed
TC-01 through TC-03 cover each branch in `step`. TC-04 uses a mixed four-event sequence to confirm independent counter accumulation with net `2`. The unknown event `"suspend"` in TC-06 was chosen because task suspension is a real RTOS concept; confirming it is silently dropped ensures the baseline does not handle task management events. TC-05 tests the pre-init guard — in real RTOS systems, calling a task body before its stack is allocated causes a stack overflow.

## :material-code-tags: Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Rtos Task Pattern baseline implementation.
     */

    #include <array>
    #include <cstdint>
    #include <iostream>
    #include <string_view>

    class TaskContract {
    public:
        bool initialize() {
            initialized_ = true;
            return initialized_;
        }

        int step(std::string_view event) {
            if (!initialized_) {
                return -1;
            }
            if (event == "tick") {
                ++processed_;
            } else if (event == "fault") {
                faults_++;
            }
            return processed_ - faults_;
        }

        int processed() const { return processed_; }
        int faults() const { return faults_; }

    private:
        bool initialized_{false};
        int processed_{0};
        int faults_{0};
    };

    int main() {
        TaskContract core;
        core.initialize();

        constexpr std::array<std::string_view, 4> kEvents{"tick", "tick", "fault", "tick"};
        for (const auto event : kEvents) {
            core.step(event);
        }

        std::cout << "[RTOS_TASK_PATTERN] processed=" << core.processed()
                  << " faults=" << core.faults() << "\n";
        return 0;
    }
    ```

=== "Example: Control Loop"
    ```cpp
    /**
     * Rtos Task Pattern example: Control Loop.
     */

    #include <array>
    #include <iostream>
    #include <string_view>

    struct Metric {
        std::string_view phase;
        int cost;
    };

    int main() {
        constexpr std::array<Metric, 4> kMetrics{
            Metric{"capture", 1},
            Metric{"validate", 1},
            Metric{"process", 2},
            Metric{"report", 1},
        };

        int total = 0;
        for (const auto& metric : kMetrics) {
            total += metric.cost;
        }

        std::cout << "Rtos Task Pattern | Control Loop | total=" << total
                  << " | module=TaskContract\n";
        return 0;
    }
    ```

=== "Example: Sensor Task"
    ```cpp
    /**
     * Rtos Task Pattern example: Sensor Task.
     */

    #include <array>
    #include <iostream>
    #include <string_view>

    struct Metric {
        std::string_view phase;
        int cost;
    };

    int main() {
        constexpr std::array<Metric, 4> kMetrics{
            Metric{"capture", 1},
            Metric{"validate", 1},
            Metric{"process", 2},
            Metric{"report", 1},
        };

        int total = 0;
        for (const auto& metric : kMetrics) {
            total += metric.cost;
        }

        std::cout << "Rtos Task Pattern | Sensor Task | total=" << total
                  << " | module=TaskContract\n";
        return 0;
    }
    ```

=== "Example: Telemetry Task"
    ```cpp
    /**
     * Rtos Task Pattern example: Telemetry Task.
     */

    #include <array>
    #include <iostream>
    #include <string_view>

    struct Metric {
        std::string_view phase;
        int cost;
    };

    int main() {
        constexpr std::array<Metric, 4> kMetrics{
            Metric{"capture", 1},
            Metric{"validate", 1},
            Metric{"process", 2},
            Metric{"report", 1},
        };

        int total = 0;
        for (const auto& metric : kMetrics) {
            total += metric.cost;
        }

        std::cout << "Rtos Task Pattern | Telemetry Task | total=" << total
                  << " | module=TaskContract\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Rtos Task Pattern example: 1.
     */

    #include <array>
    #include <iostream>
    #include <string_view>

    struct Metric {
        std::string_view phase;
        int cost;
    };

    int main() {
        constexpr std::array<Metric, 4> kMetrics{
            Metric{"capture", 1},
            Metric{"validate", 1},
            Metric{"process", 2},
            Metric{"report", 1},
        };

        int total = 0;
        for (const auto& metric : kMetrics) {
            total += metric.cost;
        }

        std::cout << "Rtos Task Pattern | 1 | total=" << total
                  << " | module=TaskContract\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Rtos Task Pattern example: 2.
     */

    #include <array>
    #include <iostream>
    #include <string_view>

    struct Metric {
        std::string_view phase;
        int cost;
    };

    int main() {
        constexpr std::array<Metric, 4> kMetrics{
            Metric{"capture", 1},
            Metric{"validate", 1},
            Metric{"process", 2},
            Metric{"report", 1},
        };

        int total = 0;
        for (const auto& metric : kMetrics) {
            total += metric.cost;
        }

        std::cout << "Rtos Task Pattern | 2 | total=" << total
                  << " | module=TaskContract\n";
        return 0;
    }
    ```

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **Stack overflow**: the most common RTOS task failure — a task with deep call chains, large local arrays, or recursive calls overflows its stack. Enable `configCHECK_FOR_STACK_OVERFLOW = 2` in FreeRTOS and use `uxTaskGetStackHighWaterMark` to monitor stack usage. Size stacks with a 2x margin over the measured high-water mark.
    - **Priority inversion**: a high-priority task blocks on a mutex held by a low-priority task that is itself preempted by a medium-priority task — the high-priority task effectively runs at the medium task's priority. Use priority inheritance mutexes (`osMutexNew` with `osMutexPrioInherit`).
    - **Busy-waiting instead of blocking**: a task that loops checking a flag without calling `vTaskDelay` or `xSemaphoreTake` consumes 100% CPU at its priority, starving all lower-priority tasks. Always use RTOS blocking primitives.

!!! danger "Safety Risk"
    In a safety-critical ventilator, if the `BreathControlTask` (highest priority) has a stack overflow, execution jumps to an arbitrary address. The patient receives no ventilation. Use `xTaskCreateStatic` with a statically allocated stack (size known at link time), enable FreeRTOS stack overflow hook (`vApplicationStackOverflowHook`), and in the hook immediately halt the motor and trigger a hardware reset rather than attempting recovery — the system is in an undefined state.

## :material-flask: Test Plan

## Overview
Implements the RTOS Task Pattern baseline via the `TaskContract` class, which enforces a task lifecycle contract (initialize before step), tracking processed ticks and fault events and returning a net score.

## Unit Under Test
- **File:** `rtos-task.cpp`
- **Pattern:** RTOS Task Pattern
- **Key Types/Functions:** `TaskContract`, `TaskContract::initialize`, `TaskContract::step`, `TaskContract::processed`, `TaskContract::faults`

## Test Cases

### TC-01: initialize() starts the task contract
- **Given:** Default-constructed `TaskContract`
- **When:** `initialize()` called
- **Then:** Returns `true`

### TC-02: Tick event models a completed task iteration
- **Given:** Initialized `TaskContract`
- **When:** `step("tick")` called once
- **Then:** `processed() == 1`, `faults() == 0`

### TC-03: Fault event models a failed or overrun task
- **Given:** Initialized `TaskContract`
- **When:** `step("fault")` called once
- **Then:** `faults() == 1`, `processed() == 0`

### TC-04: Canonical mixed sequence produces correct state
- **Given:** Initialized `TaskContract`
- **When:** `{"tick", "tick", "fault", "tick"}` processed
- **Then:** `processed() == 3`, `faults() == 1`, net score `== 2`

### TC-05: step before initialize returns -1
- **Given:** Uninitialized `TaskContract`
- **When:** `step("tick")` called
- **Then:** Returns `-1`; counters remain `0`

### TC-06: Unrecognized event is silently ignored
- **Given:** Initialized `TaskContract`
- **When:** `step("suspend")` called
- **Then:** Both counters remain `0`, returns `0`

## Edge Cases
- RTOS tasks typically have a period and a deadline; the baseline does not model timing constraints
- Task stack overflow would manifest as a fault in a real system; the baseline uses `"fault"` as a generic error signal
- `initialize()` twice must be idempotent; counters must not reset

## Expected Outputs / Assertions
- After canonical sequence: `processed() == 3`, `faults() == 1`
- Console output: `[RTOS_TASK_PATTERN] processed=3 faults=1`
- Uninitialized `step` returns `-1`

## :material-help-circle: Flashcards

???+ question "What is the RTOS Task pattern and why is it important in embedded systems?"
    An RTOS task is an independent execution context (thread) with its own stack, priority, and scheduling state. Tasks allow the firmware to be structured as independent activities — sensor sampling, control computation, communication, diagnostics — each with its own timing requirement, managed by the RTOS scheduler. Without tasks, all activities must fit in a single superloop with polling, making timing analysis and priority management impossible.

???+ question "What are the real-time / memory constraints addressed by RTOS Task?"
    Memory: each task has a statically or dynamically allocated stack. Stack size must be calculated from the worst-case call depth and local variable usage. Real-time: task priorities must satisfy the Rate-Monotonic Scheduling (RMS) theorem — assign higher priority to tasks with shorter periods. The CPU utilization bound for N tasks using RMS is `N × (2^(1/N) - 1)` (approximately 69% for large N).

???+ question "How is RTOS Task implemented in an RTOS environment?"
    On FreeRTOS: use `xTaskCreateStatic` (preferred for deterministic memory) with a `StaticTask_t` struct and a `StackType_t[]` array declared at file scope. The task function is a `void task(void*)` with an infinite loop containing the task's periodic or event-driven logic. Periodic tasks use `vTaskDelayUntil` (not `vTaskDelay`) to compensate for execution time jitter and maintain a constant period.

???+ question "What safety considerations apply to RTOS Task?"
    (1) Stack sizing: enable stack overflow detection and size stacks with 2x measured high-water mark margin. (2) Priority assignment: use schedulability analysis (RMS or EDF) to prove all tasks meet their deadlines. (3) Watchdog: each task should kick a logical watchdog channel; if any task hangs, the hardware watchdog resets the system. (4) Task isolation: use MPU to restrict each task to its own memory regions — a faulty task cannot corrupt another task's stack.

## :material-clipboard-check: Self Test

=== "Question 1"
    A `ControlTask` runs every 5 ms with WCET 1 ms. A `SensorTask` runs every 10 ms with WCET 2 ms. A `CommTask` runs every 1 ms with WCET 0.2 ms. Using RMS, assign priorities and verify the system is schedulable.

=== "Answer 1"
    RMS assigns highest priority to shortest period: CommTask (1 ms) > ControlTask (5 ms) > SensorTask (10 ms). CPU utilization: (0.2/1) + (1/5) + (2/10) = 0.2 + 0.2 + 0.2 = 0.6 = 60%. RMS schedulability bound for 3 tasks: 3 × (2^(1/3) - 1) ≈ 3 × 0.26 = 78%. Since 60% < 78%, the system is schedulable under RMS. All tasks will meet their deadlines.

=== "Question 2"
    Your `ControlTask` uses `vTaskDelay(5)` for its 5 ms period. After 1 hour of running the control loop has drifted 200 ms behind the expected schedule. What is the cause and how do you fix it?

=== "Answer 2"
    `vTaskDelay(5)` delays for 5 ms relative to when the delay call is made, not relative to the task's last wake time. Each iteration adds the task's execution time (1 ms) to the delay, so the period is actually 5 + 1 = 6 ms. Over 1 hour (3600 × 1000 ms / 6 ms ≈ 600,000 iterations), the drift is 600,000 × 1 ms = 600,000 ms — much more than 200 ms, suggesting some iterations ran faster. Fix: use `vTaskDelayUntil(&last_wake_time, pdMS_TO_TICKS(5))` which delays until exactly 5 ms after `last_wake_time`, compensating for the task's own execution time.

## :material-check-circle: Summary

- RTOS tasks provide independent execution contexts with priority-based scheduling, enabling structured real-time firmware.
- Stack size must be measured with `uxTaskGetStackHighWaterMark` and sized with 2x margin; enable stack overflow detection.
- Use `vTaskDelayUntil` instead of `vTaskDelay` for period-accurate periodic tasks.
- **Embedded tip:** Use `xTaskCreateStatic` instead of `xTaskCreate` in production firmware — static allocation eliminates the `malloc` call at task creation time, ensuring task creation never fails due to heap exhaustion, which is a critical property for safety-certified firmware.
