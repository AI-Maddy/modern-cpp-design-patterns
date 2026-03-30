# RTOS Task Pattern

## Pattern Analysis & Test Strategy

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

## Implementation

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

## Test Plan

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
