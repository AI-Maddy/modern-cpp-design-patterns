# Event Queue Pattern

## Pattern Analysis & Test Strategy

### What This Pattern Does
The `EventQueue` class implements the Event Queue Pattern baseline, maintaining an initialization flag and two counters. Each `step` call represents posting and draining one event: `"tick"` models a successfully enqueued and dispatched event (incrementing `processed`), `"fault"` models an event that caused a processing error or queue overflow (incrementing `faults`). The net return value reflects queue health. The pre-initialization guard (`step` returns `-1`) models the requirement that the queue must be allocated before any event can be posted.

### What to Test & How
- Initialization: call `initialize()` and verify it returns `true`.
- Enqueue/dispatch path: `step("tick")` increments only `processed()`.
- Fault path: `step("fault")` increments only `faults()`.
- Accumulation: apply `{"tick","tick","fault","tick"}` and assert `processed()==3`, `faults()==1`, return `==2`.
- Pre-init guard: `step("tick")` before `initialize()` returns `-1` with counters at `0`.
- Unknown event: `step("timeout")` leaves both counters at `0` and returns `0`.
- Console output: verify `[EVENT_QUEUE_PATTERN] processed=3 faults=1`.

### How the Test Cases Were Developed
TC-01 through TC-03 cover each of the three code branches in `step`. TC-04 applies a mixed four-event sequence to verify independent counter accumulation — the chosen sequence (`3 ticks, 1 fault`) produces a net of `2`, which is easy to verify independently. The unknown event `"timeout"` in TC-06 was chosen because timeouts are a real event-queue concept; confirming it is silently dropped ensures the queue does not process unregistered event types. TC-05 probes the guard boundary at the most safety-critical point.

## Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Event Queue Pattern baseline implementation.
     */

    #include <array>
    #include <cstdint>
    #include <iostream>
    #include <string_view>

    class EventQueue {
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
        EventQueue core;
        core.initialize();

        constexpr std::array<std::string_view, 4> kEvents{"tick", "tick", "fault", "tick"};
        for (const auto event : kEvents) {
            core.step(event);
        }

        std::cout << "[EVENT_QUEUE_PATTERN] processed=" << core.processed()
                  << " faults=" << core.faults() << "\n";
        return 0;
    }
    ```

=== "Example: Interrupt Events"
    ```cpp
    /**
     * Event Queue Pattern example: Interrupt Events.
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

        std::cout << "Event Queue Pattern | Interrupt Events | total=" << total
                  << " | module=EventQueue\n";
        return 0;
    }
    ```

=== "Example: RTOS Events"
    ```cpp
    /**
     * Event Queue Pattern example: Rtos Events.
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

        std::cout << "Event Queue Pattern | Rtos Events | total=" << total
                  << " | module=EventQueue\n";
        return 0;
    }
    ```

=== "Example: State Machine"
    ```cpp
    /**
     * Event Queue Pattern example: State Machine.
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

        std::cout << "Event Queue Pattern | State Machine | total=" << total
                  << " | module=EventQueue\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Event Queue Pattern example: 1.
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

        std::cout << "Event Queue Pattern | 1 | total=" << total
                  << " | module=EventQueue\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Event Queue Pattern example: 2.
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

        std::cout << "Event Queue Pattern | 2 | total=" << total
                  << " | module=EventQueue\n";
        return 0;
    }
    ```

## Test Plan

## Overview
Implements the Event Queue Pattern baseline via the `EventQueue` class, which counts queued ticks and fault events and guards against use before initialization, returning the net count on each step.

## Unit Under Test
- **File:** `event-queue.cpp`
- **Pattern:** Event Queue Pattern
- **Key Types/Functions:** `EventQueue`, `EventQueue::initialize`, `EventQueue::step`, `EventQueue::processed`, `EventQueue::faults`

## Test Cases

### TC-01: initialize() returns true
- **Given:** Default-constructed `EventQueue`
- **When:** `initialize()` called
- **Then:** Returns `true`

### TC-02: Tick event is enqueued/processed
- **Given:** Initialized `EventQueue`
- **When:** `step("tick")` called once
- **Then:** `processed() == 1`, `faults() == 0`

### TC-03: Fault event increments fault counter
- **Given:** Initialized `EventQueue`
- **When:** `step("fault")` called once
- **Then:** `faults() == 1`, `processed() == 0`

### TC-04: Mixed sequence yields correct state
- **Given:** Initialized `EventQueue`
- **When:** `{"tick", "tick", "fault", "tick"}` processed
- **Then:** `processed() == 3`, `faults() == 1`, return `== 2`

### TC-05: step before initialize returns -1
- **Given:** Uninitialized `EventQueue`
- **When:** `step("tick")` called
- **Then:** Returns `-1`; both counters at `0`

### TC-06: Unrecognized event type is dropped
- **Given:** Initialized `EventQueue`
- **When:** `step("timeout")` called
- **Then:** Both counters remain `0`, returns `0`

## Edge Cases
- Event queues typically have a finite capacity; the baseline does not model overflow—verify behavior when fault count exceeds processed count
- Thread-safety is not modeled in the baseline; concurrent `step` calls require external synchronization
- `initialize()` idempotency: repeated calls must not reset counters

## Expected Outputs / Assertions
- After canonical sequence: `processed() == 3`, `faults() == 1`
- Console output: `[EVENT_QUEUE_PATTERN] processed=3 faults=1`
- Uninitialized `step` returns `-1`
