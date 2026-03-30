# Safety Monitor Pattern

## Pattern Analysis & Test Strategy

### What This Pattern Does
The `SafetyMonitor` class implements the Safety Monitor Pattern baseline, tracking healthy check events (`step("tick")` — incrementing `processed`) and safety violations (`step("fault")` — incrementing `faults`). The net health score (`processed - faults`) quantifies system safety state. The pre-initialization guard returning `-1` models the requirement that the monitor must be armed — thresholds configured and channels enabled — before any safety check can be evaluated.

### What to Test & How
- Monitor arming: call `initialize()` and verify it returns `true`.
- Healthy check: `step("tick")` increments only `processed()`.
- Violation detected: `step("fault")` increments only `faults()`.
- Safety score accumulation: apply `{"tick","tick","fault","tick"}` and assert `processed()==3`, `faults()==1`, net score `==2`.
- Pre-arm guard: `step("tick")` before `initialize()` returns `-1` with counters at `0`.
- Unknown event: `step("alert")` leaves both counters at `0` and returns `0`.
- Console output: verify `[SAFETY_MONITOR_PATTERN] processed=3 faults=1`.

### How the Test Cases Were Developed
TC-01 through TC-03 cover each branch in `step`. TC-04 uses a mixed four-event sequence with net score `2` to confirm independent accumulation. The unknown event `"alert"` in TC-06 was chosen deliberately — alerts are a real safety monitor concept, and confirming this is dropped ensures the monitor does not conflate alert generation with primary check events. TC-05 tests the guard condition, critical since evaluating safety checks against an unconfigured monitor could produce false healthy readings.

## Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Safety Monitor Pattern baseline implementation.
     */

    #include <array>
    #include <cstdint>
    #include <iostream>
    #include <string_view>

    class SafetyMonitor {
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
        SafetyMonitor core;
        core.initialize();

        constexpr std::array<std::string_view, 4> kEvents{"tick", "tick", "fault", "tick"};
        for (const auto event : kEvents) {
            core.step(event);
        }

        std::cout << "[SAFETY_MONITOR_PATTERN] processed=" << core.processed()
                  << " faults=" << core.faults() << "\n";
        return 0;
    }
    ```

=== "Example: Fault Tree"
    ```cpp
    /**
     * Safety Monitor Pattern example: Fault Tree.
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

        std::cout << "Safety Monitor Pattern | Fault Tree | total=" << total
                  << " | module=SafetyMonitor\n";
        return 0;
    }
    ```

=== "Example: Range Check"
    ```cpp
    /**
     * Safety Monitor Pattern example: Range Check.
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

        std::cout << "Safety Monitor Pattern | Range Check | total=" << total
                  << " | module=SafetyMonitor\n";
        return 0;
    }
    ```

=== "Example: Sensor Validity"
    ```cpp
    /**
     * Safety Monitor Pattern example: Sensor Validity.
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

        std::cout << "Safety Monitor Pattern | Sensor Validity | total=" << total
                  << " | module=SafetyMonitor\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Safety Monitor Pattern example: 1.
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

        std::cout << "Safety Monitor Pattern | 1 | total=" << total
                  << " | module=SafetyMonitor\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Safety Monitor Pattern example: 2.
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

        std::cout << "Safety Monitor Pattern | 2 | total=" << total
                  << " | module=SafetyMonitor\n";
        return 0;
    }
    ```

## Test Plan

## Overview
Implements the Safety Monitor Pattern baseline via the `SafetyMonitor` class, which tracks monitored (processed) events and safety violations (faults), returning a net health score, with a guard against pre-initialization use.

## Unit Under Test
- **File:** `safety-monitor.cpp`
- **Pattern:** Safety Monitor Pattern
- **Key Types/Functions:** `SafetyMonitor`, `SafetyMonitor::initialize`, `SafetyMonitor::step`, `SafetyMonitor::processed`, `SafetyMonitor::faults`

## Test Cases

### TC-01: initialize() arms the monitor
- **Given:** Default-constructed `SafetyMonitor`
- **When:** `initialize()` called
- **Then:** Returns `true`

### TC-02: Tick event represents a healthy check passing
- **Given:** Initialized `SafetyMonitor`
- **When:** `step("tick")` called once
- **Then:** `processed() == 1`, `faults() == 0`

### TC-03: Fault event represents a safety violation
- **Given:** Initialized `SafetyMonitor`
- **When:** `step("fault")` called once
- **Then:** `faults() == 1`, `processed() == 0`

### TC-04: Canonical mixed sequence yields correct safety score
- **Given:** Initialized `SafetyMonitor`
- **When:** `{"tick", "tick", "fault", "tick"}` processed
- **Then:** `processed() == 3`, `faults() == 1`, net health score `== 2`

### TC-05: step before initialize returns -1
- **Given:** Uninitialized `SafetyMonitor`
- **When:** `step("tick")` called
- **Then:** Returns `-1`; counters remain `0`

### TC-06: Unknown event does not affect safety counters
- **Given:** Initialized `SafetyMonitor`
- **When:** `step("alert")` called
- **Then:** Both counters remain `0`, returns `0`

## Edge Cases
- Safety monitors in real systems may trigger protective actions (e.g., shutdown) when faults exceed a threshold; this baseline only counts
- Consecutive fault events drive the net health score negative; callers must interpret negative values as degraded-safety state
- `initialize()` called repeatedly must be idempotent

## Expected Outputs / Assertions
- After canonical sequence: `processed() == 3`, `faults() == 1`
- Console output: `[SAFETY_MONITOR_PATTERN] processed=3 faults=1`
- Uninitialized `step` returns `-1`
