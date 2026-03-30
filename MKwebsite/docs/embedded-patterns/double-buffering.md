# Double Buffering Pattern

## Pattern Analysis & Test Strategy

### What This Pattern Does
The `DoubleBuffer` class implements the Double Buffering Pattern baseline by maintaining an initialization flag and two integer counters. Each `step` call routes the event string: `"tick"` represents a successful buffer swap (back-to-front), incrementing `processed`; `"fault"` represents a failed or torn swap, incrementing `faults`. The net score (`processed - faults`) reflects the reliability of the double-buffer exchange mechanism. The pre-initialization guard (`step` returns `-1` before `initialize`) models the requirement that both buffers must be allocated before any swap can occur.

### What to Test & How
- Initialization gate: call `initialize()` and verify it returns `true`.
- Tick path: call `step("tick")` and assert only `processed()` changes.
- Fault path: call `step("fault")` and assert only `faults()` changes.
- Accumulation: apply `{"tick","tick","fault","tick"}` and assert `processed()==3`, `faults()==1`, return `==2`.
- Pre-init guard: call `step("tick")` before `initialize()` and assert return `-1` with counters at `0`.
- Unknown event: call `step("swap")` and assert both counters remain `0`.
- Verify console output: `[DOUBLE_BUFFERING_PATTERN] processed=3 faults=1`.

### How the Test Cases Were Developed
TC-01 through TC-03 each target one of the three code paths in `step` (guard / tick / fault). TC-04 uses a mixed sequence to confirm both counters accumulate independently — a sequence with three ticks and one fault gives a non-trivial net of `2`. The unknown event in TC-06 is `"swap"`, a word directly related to double buffering, chosen to ensure semantically adjacent strings do not accidentally match a registered event. TC-05 probes the guard condition boundary, which is the most safety-critical behavior for a buffer that must not be read before both halves are ready.

## Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Double Buffering Pattern baseline implementation.
     */

    #include <array>
    #include <cstdint>
    #include <iostream>
    #include <string_view>

    class DoubleBuffer {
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
        DoubleBuffer core;
        core.initialize();

        constexpr std::array<std::string_view, 4> kEvents{"tick", "tick", "fault", "tick"};
        for (const auto event : kEvents) {
            core.step(event);
        }

        std::cout << "[DOUBLE_BUFFERING_PATTERN] processed=" << core.processed()
                  << " faults=" << core.faults() << "\n";
        return 0;
    }
    ```

=== "Example: Display Refresh"
    ```cpp
    /**
     * Double Buffering Pattern example: Display Refresh.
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

        std::cout << "Double Buffering Pattern | Display Refresh | total=" << total
                  << " | module=DoubleBuffer\n";
        return 0;
    }
    ```

=== "Example: DMA"
    ```cpp
    /**
     * Double Buffering Pattern example: Dma.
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

        std::cout << "Double Buffering Pattern | Dma | total=" << total
                  << " | module=DoubleBuffer\n";
        return 0;
    }
    ```

=== "Example: Sensor Stream"
    ```cpp
    /**
     * Double Buffering Pattern example: Sensor Stream.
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

        std::cout << "Double Buffering Pattern | Sensor Stream | total=" << total
                  << " | module=DoubleBuffer\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Double Buffering Pattern example: 1.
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

        std::cout << "Double Buffering Pattern | 1 | total=" << total
                  << " | module=DoubleBuffer\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Double Buffering Pattern example: 2.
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

        std::cout << "Double Buffering Pattern | 2 | total=" << total
                  << " | module=DoubleBuffer\n";
        return 0;
    }
    ```

## Test Plan

## Overview
Implements the Double Buffering Pattern baseline via the `DoubleBuffer` class, which tracks processed ticks and fault events, returns a net score, and requires explicit initialization before use.

## Unit Under Test
- **File:** `double-buffering.cpp`
- **Pattern:** Double Buffering Pattern
- **Key Types/Functions:** `DoubleBuffer`, `DoubleBuffer::initialize`, `DoubleBuffer::step`, `DoubleBuffer::processed`, `DoubleBuffer::faults`

## Test Cases

### TC-01: initialize() marks object ready
- **Given:** Default-constructed `DoubleBuffer`
- **When:** `initialize()` called
- **Then:** Returns `true`

### TC-02: Tick event increments processed counter
- **Given:** Initialized `DoubleBuffer`
- **When:** `step("tick")` called once
- **Then:** `processed() == 1`, `faults() == 0`

### TC-03: Fault event increments fault counter only
- **Given:** Initialized `DoubleBuffer`
- **When:** `step("fault")` called once
- **Then:** `faults() == 1`, `processed() == 0`

### TC-04: Canonical mixed sequence yields correct net score
- **Given:** Initialized `DoubleBuffer`
- **When:** `{"tick", "tick", "fault", "tick"}` processed
- **Then:** `processed() == 3`, `faults() == 1`, final `step` return `== 2`

### TC-05: step before initialize returns -1
- **Given:** Uninitialized `DoubleBuffer`
- **When:** `step("tick")` called
- **Then:** Returns `-1`; counters unchanged at `0`

### TC-06: Unknown event is a no-op
- **Given:** Initialized `DoubleBuffer`
- **When:** `step("swap")` called (not `"tick"` or `"fault"`)
- **Then:** `processed() == 0`, `faults() == 0`, returns `0`

## Edge Cases
- All-fault sequences push net score negative; callers should handle negative returns
- Double-call to `initialize()` must not reset counters
- Event strings are compared by value; case-sensitive: `"Tick"` is not `"tick"`

## Expected Outputs / Assertions
- After canonical sequence: `processed() == 3`, `faults() == 1`
- Console output: `[DOUBLE_BUFFERING_PATTERN] processed=3 faults=1`
- Uninitialized `step` returns `-1`
