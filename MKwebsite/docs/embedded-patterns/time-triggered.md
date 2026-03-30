# Time-Triggered Architecture

## Pattern Analysis & Test Strategy

### What This Pattern Does
The `TimeTriggeredKernel` class implements the Time-Triggered Architecture baseline, simulating a cooperative scheduler where tasks execute in fixed time slots. `step("tick")` models a time slot that was successfully dispatched and completed (incrementing `processed`), while `step("fault")` models a missed or overrun time slot — a deadline violation (incrementing `faults`). The net score quantifies scheduler reliability. The pre-initialization guard returning `-1` models the requirement that the kernel must be configured with a static schedule table before any time slot can be activated.

### What to Test & How
- Kernel start: call `initialize()` and verify it returns `true`.
- Successful slot: `step("tick")` increments only `processed()`.
- Overrun/missed slot: `step("fault")` increments only `faults()`.
- Accumulation: apply `{"tick","tick","fault","tick"}` and assert `processed()==3`, `faults()==1`, return `==2`.
- Pre-init guard: `step("tick")` before `initialize()` returns `-1` with counters at `0`.
- Unknown event: `step("schedule")` leaves both counters at `0` and returns `0`.
- Console output: verify `[TIME_TRIGGERED_ARCHITECTURE] processed=3 faults=1`.

### How the Test Cases Were Developed
TC-01 through TC-03 cover each branch in `step`. TC-04 uses a mixed sequence confirming independent counter accumulation with net score `2`. The unknown event `"schedule"` in TC-06 was chosen because scheduling is a real TTA concept; confirming it is silently dropped ensures the kernel does not conflate schedule-management events with slot execution events. TC-05 tests the pre-init guard — in real TTA systems, executing a task before the schedule table is loaded produces undefined behavior.

## Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Time Triggered Architecture baseline implementation.
     */

    #include <array>
    #include <cstdint>
    #include <iostream>
    #include <string_view>

    class TimeTriggeredKernel {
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
        TimeTriggeredKernel core;
        core.initialize();

        constexpr std::array<std::string_view, 4> kEvents{"tick", "tick", "fault", "tick"};
        for (const auto event : kEvents) {
            core.step(event);
        }

        std::cout << "[TIME_TRIGGERED_ARCHITECTURE] processed=" << core.processed()
                  << " faults=" << core.faults() << "\n";
        return 0;
    }
    ```

=== "Example: Automotive"
    ```cpp
    /**
     * Time Triggered Architecture example: Automotive.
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

        std::cout << "Time Triggered Architecture | Automotive | total=" << total
                  << " | module=TimeTriggeredKernel\n";
        return 0;
    }
    ```

=== "Example: Safety Loop"
    ```cpp
    /**
     * Time Triggered Architecture example: Safety Loop.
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

        std::cout << "Time Triggered Architecture | Safety Loop | total=" << total
                  << " | module=TimeTriggeredKernel\n";
        return 0;
    }
    ```

=== "Example: Scheduler"
    ```cpp
    /**
     * Time Triggered Architecture example: Scheduler.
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

        std::cout << "Time Triggered Architecture | Scheduler | total=" << total
                  << " | module=TimeTriggeredKernel\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Time Triggered Architecture example: 1.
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

        std::cout << "Time Triggered Architecture | 1 | total=" << total
                  << " | module=TimeTriggeredKernel\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Time Triggered Architecture example: 2.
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

        std::cout << "Time Triggered Architecture | 2 | total=" << total
                  << " | module=TimeTriggeredKernel\n";
        return 0;
    }
    ```

## Test Plan

## Overview
Implements the Time-Triggered Architecture baseline via the `TimeTriggeredKernel` class, which simulates a scheduler that processes periodic tick events and fault events, tracking counts and returning a net score, with a guard against pre-initialization use.

## Unit Under Test
- **File:** `tta.cpp`
- **Pattern:** Time Triggered Architecture
- **Key Types/Functions:** `TimeTriggeredKernel`, `TimeTriggeredKernel::initialize`, `TimeTriggeredKernel::step`, `TimeTriggeredKernel::processed`, `TimeTriggeredKernel::faults`

## Test Cases

### TC-01: initialize() starts the kernel
- **Given:** Default-constructed `TimeTriggeredKernel`
- **When:** `initialize()` called
- **Then:** Returns `true`

### TC-02: Tick event represents a scheduled time slot execution
- **Given:** Initialized `TimeTriggeredKernel`
- **When:** `step("tick")` called once
- **Then:** `processed() == 1`, `faults() == 0`

### TC-03: Fault event represents a missed or overrun time slot
- **Given:** Initialized `TimeTriggeredKernel`
- **When:** `step("fault")` called once
- **Then:** `faults() == 1`, `processed() == 0`

### TC-04: Canonical mixed sequence produces correct scheduler state
- **Given:** Initialized `TimeTriggeredKernel`
- **When:** `{"tick", "tick", "fault", "tick"}` processed
- **Then:** `processed() == 3`, `faults() == 1`, net `== 2`

### TC-05: step before initialize returns -1
- **Given:** Uninitialized `TimeTriggeredKernel`
- **When:** `step("tick")` called
- **Then:** Returns `-1`; counters remain `0`

### TC-06: Unknown event is silently ignored
- **Given:** Initialized `TimeTriggeredKernel`
- **When:** `step("schedule")` called
- **Then:** Both counters remain `0`, returns `0`

## Edge Cases
- TTA systems have strictly periodic task schedules; the baseline does not enforce timing
- Deadline violations in real TTA would trigger safety reactions; the baseline uses `"fault"` as a generic overrun signal
- `initialize()` twice must be idempotent; counters must not reset

## Expected Outputs / Assertions
- After canonical sequence: `processed() == 3`, `faults() == 1`
- Console output: `[TIME_TRIGGERED_ARCHITECTURE] processed=3 faults=1`
- Uninitialized `step` returns `-1`
