# Circular Buffer Pattern

## Pattern Analysis & Test Strategy

### What This Pattern Does
The `RingBuffer` class implements the Circular Buffer Pattern baseline by maintaining an initialization flag and two integer counters (`processed`, `faults`). On each `step` call it routes the event string to the appropriate counter — `"tick"` increments `processed`, `"fault"` increments `faults` — and returns the net count (`processed - faults`). The pre-initialization guard ensures the buffer cannot be used before it is armed, returning `-1` if `step` is called on an uninitialized instance.

### What to Test & How
- Initialization gate: call `initialize()` and assert it returns `true`; then verify that `step` calls no longer return `-1`.
- Counter isolation: call `step("tick")` and confirm only `processed()` increments; call `step("fault")` and confirm only `faults()` increments.
- Net score formula: apply `{"tick","tick","fault","tick"}` and assert `processed()==3`, `faults()==1`, and the last `step` return value is `2`.
- Guard condition: call `step("tick")` before `initialize()` and assert the return is `-1` with both counters at `0`.
- Unknown event: call `step("overflow")` on an initialized buffer and assert both counters remain `0` with return `0`.
- Console output: capture stdout and verify the line `[CIRCULAR_BUFFER_PATTERN] processed=3 faults=1` is emitted after the canonical sequence.

### How the Test Cases Were Developed
TC-01 through TC-03 map one-to-one to the three branches inside `step` (guard / tick / fault). TC-04 uses a four-event mixed sequence specifically chosen so that `processed` and `faults` are each non-zero and differ, making the net score unambiguous (`3-1=2`). TC-05 isolates the pre-init guard boundary — the most safety-critical behavior for a buffer that should not be read before it is ready. TC-06 covers the implicit else/default branch for unrecognized event strings, confirming the function is side-effect-free for unknown input.

## Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Circular Buffer Pattern baseline implementation.
     */

    #include <array>
    #include <cstdint>
    #include <iostream>
    #include <string_view>

    class RingBuffer {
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
        RingBuffer core;
        core.initialize();

        constexpr std::array<std::string_view, 4> kEvents{"tick", "tick", "fault", "tick"};
        for (const auto event : kEvents) {
            core.step(event);
        }

        std::cout << "[CIRCULAR_BUFFER_PATTERN] processed=" << core.processed()
                  << " faults=" << core.faults() << "\n";
        return 0;
    }
    ```

=== "Example: Logging"
    ```cpp
    /**
     * Circular Buffer Pattern example: Logging.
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

        std::cout << "Circular Buffer Pattern | Logging | total=" << total
                  << " | module=RingBuffer\n";
        return 0;
    }
    ```

=== "Example: Telemetry"
    ```cpp
    /**
     * Circular Buffer Pattern example: Telemetry.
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

        std::cout << "Circular Buffer Pattern | Telemetry | total=" << total
                  << " | module=RingBuffer\n";
        return 0;
    }
    ```

=== "Example: UART RX"
    ```cpp
    /**
     * Circular Buffer Pattern example: Uart Rx.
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

        std::cout << "Circular Buffer Pattern | Uart Rx | total=" << total
                  << " | module=RingBuffer\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Circular Buffer Pattern example: 1.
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

        std::cout << "Circular Buffer Pattern | 1 | total=" << total
                  << " | module=RingBuffer\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Circular Buffer Pattern example: 2.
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

        std::cout << "Circular Buffer Pattern | 2 | total=" << total
                  << " | module=RingBuffer\n";
        return 0;
    }
    ```

## Test Plan

## Overview
Implements the Circular Buffer Pattern baseline via the `RingBuffer` class, which tracks processed ticks and fault events, returning the net score (processed minus faults) on each step call and guarding against use before initialization.

## Unit Under Test
- **File:** `circular-buffer.cpp`
- **Pattern:** Circular Buffer Pattern
- **Key Types/Functions:** `RingBuffer`, `RingBuffer::initialize`, `RingBuffer::step`, `RingBuffer::processed`, `RingBuffer::faults`

## Test Cases

### TC-01: initialize() returns true and marks object ready
- **Given:** A default-constructed `RingBuffer`
- **When:** `initialize()` is called
- **Then:** Returns `true`; subsequent `step` calls no longer return `-1`

### TC-02: Tick event increments processed counter
- **Given:** An initialized `RingBuffer`
- **When:** `step("tick")` is called once
- **Then:** `processed()` returns `1`, `faults()` returns `0`

### TC-03: Fault event increments fault counter only
- **Given:** An initialized `RingBuffer`
- **When:** `step("fault")` is called once
- **Then:** `faults()` returns `1`, `processed()` returns `0`

### TC-04: Mixed sequence gives correct net score
- **Given:** An initialized `RingBuffer`
- **When:** Events `{"tick", "tick", "fault", "tick"}` are processed in order
- **Then:** `processed() == 3`, `faults() == 1`, final `step` return value `== 2`

### TC-05: step on uninitialized object returns -1
- **Given:** A freshly constructed `RingBuffer` (not initialized)
- **When:** `step("tick")` is called
- **Then:** Returns `-1`; `processed()` and `faults()` remain `0`

### TC-06: Unknown event does not change any counter
- **Given:** An initialized `RingBuffer`
- **When:** `step("overflow")` is called (not `"tick"` or `"fault"`)
- **Then:** `processed()` stays `0`, `faults()` stays `0`, return value is `0`

## Edge Cases
- Multiple consecutive fault events: `faults()` increases each time, net score can go negative
- Calling `initialize()` repeatedly is safe and idempotent
- Very long event sequences: counters are plain `int`; test for overflow at INT_MAX boundary

## Expected Outputs / Assertions
- After canonical sequence: `processed() == 3`, `faults() == 1`
- Console output: `[CIRCULAR_BUFFER_PATTERN] processed=3 faults=1`
- `step` before `initialize` returns `-1`
