# Active Object Pattern

## Pattern Analysis & Test Strategy

### What This Pattern Does
The `ActiveObject` class implements the Active Object Pattern baseline by maintaining an internal initialization guard and two integer counters (`processed` and `faults`). On each `step` call it inspects the event string — incrementing `processed` for `"tick"` events and `faults` for `"fault"` events — then returns the net score (`processed - faults`). Calling `step` before `initialize` short-circuits with `-1`, enforcing the mandatory lifecycle order.

### What to Test & How
- Verify `initialize()` returns `true` and transitions the object from uninitialized to ready — inspect the return value directly.
- Confirm `step("tick")` increments only `processed()` and that `step("fault")` increments only `faults()` — call each in isolation and assert both counters after each call.
- Validate the net score formula: apply the canonical sequence `{"tick","tick","fault","tick"}` and assert `processed()==3`, `faults()==1`, and the final return value of `step` equals `2`.
- Guard condition: call `step` on an uninitialized object and assert the return value is `-1` with counters unchanged at `0`.
- Unknown-event no-op: call `step("unknown_event")` on an initialized object and assert both counters remain `0` and the return value is `0`.
- Capture stdout and verify the console tag `[ACTIVE_OBJECT_PATTERN] processed=3 faults=1` appears after the canonical sequence.

### How the Test Cases Were Developed
TC-01 through TC-03 directly map to the three code branches in `step`: the pre-init guard, the `"tick"` branch, and the `"fault"` branch — one case each to confirm each branch executes independently. TC-04 exercises the accumulation path with a mixed sequence chosen to produce a non-trivial net score of 2, giving confidence that both counters are maintained independently. TC-05 targets the guard condition boundary (before vs. after `initialize`) and TC-06 targets the implicit `else` branch for unrecognized events, ensuring the function is a total function with no side-effects for unexpected input.

## Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Active Object Pattern baseline implementation.
     */

    #include <array>
    #include <cstdint>
    #include <iostream>
    #include <string_view>

    class ActiveObject {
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
        ActiveObject core;
        core.initialize();

        constexpr std::array<std::string_view, 4> kEvents{"tick", "tick", "fault", "tick"};
        for (const auto event : kEvents) {
            core.step(event);
        }

        std::cout << "[ACTIVE_OBJECT_PATTERN] processed=" << core.processed()
                  << " faults=" << core.faults() << "\n";
        return 0;
    }
    ```

=== "Example: Motor Control"
    ```cpp
    /**
     * Active Object Pattern example: Motor Control.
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

        std::cout << "Active Object Pattern | Motor Control | total=" << total
                  << " | module=ActiveObject\n";
        return 0;
    }
    ```

=== "Example: Telemetry"
    ```cpp
    /**
     * Active Object Pattern example: Telemetry.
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

        std::cout << "Active Object Pattern | Telemetry | total=" << total
                  << " | module=ActiveObject\n";
        return 0;
    }
    ```

=== "Example: Sensor Fusion"
    ```cpp
    /**
     * Active Object Pattern example: Sensor Fusion.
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

        std::cout << "Active Object Pattern | Sensor Fusion | total=" << total
                  << " | module=ActiveObject\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Active Object Pattern example: 1.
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

        std::cout << "Active Object Pattern | 1 | total=" << total
                  << " | module=ActiveObject\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Active Object Pattern example: 2.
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

        std::cout << "Active Object Pattern | 2 | total=" << total
                  << " | module=ActiveObject\n";
        return 0;
    }
    ```

## Test Plan

## Overview
Implements the Active Object Pattern baseline via the `ActiveObject` class, which processes a stream of string events (`"tick"` and `"fault"`), incrementing separate counters and returning a net score of processed minus faults.

## Unit Under Test
- **File:** `active-object.cpp`
- **Pattern:** Active Object Pattern
- **Key Types/Functions:** `ActiveObject`, `ActiveObject::initialize`, `ActiveObject::step`, `ActiveObject::processed`, `ActiveObject::faults`

## Test Cases

### TC-01: Successful initialization returns true
- **Given:** A default-constructed `ActiveObject` (uninitialized)
- **When:** `initialize()` is called
- **Then:** Returns `true` and the object is considered initialized

### TC-02: Normal tick event increments processed counter
- **Given:** An initialized `ActiveObject` with `processed == 0`
- **When:** `step("tick")` is called
- **Then:** `processed()` returns `1` and `faults()` returns `0`

### TC-03: Fault event increments fault counter
- **Given:** An initialized `ActiveObject` with `faults == 0`
- **When:** `step("fault")` is called
- **Then:** `faults()` returns `1` and `processed()` remains `0`

### TC-04: Mixed event sequence produces correct net score
- **Given:** An initialized `ActiveObject`
- **When:** The event sequence `{"tick", "tick", "fault", "tick"}` is processed
- **Then:** `processed()` returns `3`, `faults()` returns `1`, and the final `step` return value is `2`

### TC-05: step returns -1 when called before initialize
- **Given:** A freshly constructed `ActiveObject` (not yet initialized)
- **When:** `step("tick")` is called
- **Then:** Returns `-1` and `processed()` and `faults()` both remain `0`

### TC-06: Unknown event string is silently ignored
- **Given:** An initialized `ActiveObject`
- **When:** `step("unknown_event")` is called
- **Then:** Returns `0` (processed - faults unchanged), `processed()` stays `0`, `faults()` stays `0`

## Edge Cases
- Calling `step` on an uninitialized object must return `-1` without mutating any counter
- Calling `initialize()` multiple times should be idempotent (stays initialized, counters unchanged)
- Event strings that are neither `"tick"` nor `"fault"` must not affect either counter
- All-fault sequence: `processed()` remains `0`, `faults()` equals the number of fault events

## Expected Outputs / Assertions
- `initialize()` returns `true`
- After `{"tick", "tick", "fault", "tick"}`: `processed() == 3`, `faults() == 1`
- `step` return value at end of canonical sequence equals `2` (`3 - 1`)
- Console output contains `[ACTIVE_OBJECT_PATTERN] processed=3 faults=1`
- `step` on uninitialized object returns `-1`
