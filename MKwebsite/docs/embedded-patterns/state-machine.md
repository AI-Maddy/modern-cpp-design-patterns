# State Machine Pattern

## Pattern Analysis & Test Strategy

### What This Pattern Does
The `StateEngine` class implements the State Machine Pattern baseline, tracking valid state transitions (`step("tick")` — incrementing `processed`) and invalid or rejected transitions (`step("fault")` — incrementing `faults`). The net score reflects the transition reliability of the state machine. The pre-initialization guard returning `-1` models the requirement that the state engine must be configured with initial state and transition table before any event can drive a transition.

### What to Test & How
- Engine activation: call `initialize()` and verify it returns `true`.
- Valid transition: `step("tick")` increments only `processed()`.
- Invalid/rejected transition: `step("fault")` increments only `faults()`.
- Accumulation: apply `{"tick","tick","fault","tick"}` and assert `processed()==3`, `faults()==1`, return `==2`.
- Pre-init guard: `step("tick")` before `initialize()` returns `-1` with counters at `0`.
- Unknown event: `step("reset")` leaves both counters at `0` and returns `0`.
- Console output: verify `[STATE_MACHINE_PATTERN] processed=3 faults=1`.

### How the Test Cases Were Developed
TC-01 through TC-03 cover each branch in `step`. TC-04 uses a mixed four-event sequence with net score `2` to confirm independent counter accumulation. The unknown event `"reset"` in TC-06 was chosen because state machine resets are a real concept; confirming it is silently dropped ensures the baseline does not accidentally handle state management events through the `step` interface. TC-05 tests the guard condition at the initialization boundary.

## Implementation

=== "Main Implementation"
    ```cpp
    /**
     * State Machine Pattern baseline implementation.
     */

    #include <array>
    #include <cstdint>
    #include <iostream>
    #include <string_view>

    class StateEngine {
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
        StateEngine core;
        core.initialize();

        constexpr std::array<std::string_view, 4> kEvents{"tick", "tick", "fault", "tick"};
        for (const auto event : kEvents) {
            core.step(event);
        }

        std::cout << "[STATE_MACHINE_PATTERN] processed=" << core.processed()
                  << " faults=" << core.faults() << "\n";
        return 0;
    }
    ```

=== "Example: Automotive"
    ```cpp
    /**
     * State Machine Pattern example: Automotive.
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

        std::cout << "State Machine Pattern | Automotive | total=" << total
                  << " | module=StateEngine\n";
        return 0;
    }
    ```

=== "Example: Fault Handling"
    ```cpp
    /**
     * State Machine Pattern example: Fault Handling.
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

        std::cout << "State Machine Pattern | Fault Handling | total=" << total
                  << " | module=StateEngine\n";
        return 0;
    }
    ```

=== "Example: Medical Device"
    ```cpp
    /**
     * State Machine Pattern example: Medical Device.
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

        std::cout << "State Machine Pattern | Medical Device | total=" << total
                  << " | module=StateEngine\n";
        return 0;
    }
    ```

=== "Example: RTOS"
    ```cpp
    /**
     * State Machine Pattern example: Rtos.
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

        std::cout << "State Machine Pattern | Rtos | total=" << total
                  << " | module=StateEngine\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * State Machine Pattern example: 1.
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

        std::cout << "State Machine Pattern | 1 | total=" << total
                  << " | module=StateEngine\n";
        return 0;
    }
    ```

## Test Plan

## Overview
Implements the State Machine Pattern baseline via the `StateEngine` class, which tracks processed state transitions (ticks) and fault events, returning a net score, with a guard against pre-initialization use.

## Unit Under Test
- **File:** `state-machine.cpp`
- **Pattern:** State Machine Pattern
- **Key Types/Functions:** `StateEngine`, `StateEngine::initialize`, `StateEngine::step`, `StateEngine::processed`, `StateEngine::faults`

## Test Cases

### TC-01: initialize() activates the state engine
- **Given:** Default-constructed `StateEngine`
- **When:** `initialize()` called
- **Then:** Returns `true`

### TC-02: Tick event models a valid state transition
- **Given:** Initialized `StateEngine`
- **When:** `step("tick")` called once
- **Then:** `processed() == 1`, `faults() == 0`

### TC-03: Fault event models an invalid or rejected transition
- **Given:** Initialized `StateEngine`
- **When:** `step("fault")` called once
- **Then:** `faults() == 1`, `processed() == 0`

### TC-04: Canonical mixed sequence yields correct state
- **Given:** Initialized `StateEngine`
- **When:** `{"tick", "tick", "fault", "tick"}` processed
- **Then:** `processed() == 3`, `faults() == 1`, net `== 2`

### TC-05: step before initialize returns -1
- **Given:** Uninitialized `StateEngine`
- **When:** `step("tick")` called
- **Then:** Returns `-1`; counters remain `0`

### TC-06: Unknown event is silently discarded
- **Given:** Initialized `StateEngine`
- **When:** `step("reset")` called
- **Then:** Both counters remain `0`, returns `0`

## Edge Cases
- State machines in real embedded systems maintain a current-state variable; the baseline omits state tracking and only counts transitions
- Re-entrant events during a transition handler must be queued; not modeled here
- `initialize()` twice must be idempotent

## Expected Outputs / Assertions
- After canonical sequence: `processed() == 3`, `faults() == 1`
- Console output: `[STATE_MACHINE_PATTERN] processed=3 faults=1`
- Uninitialized `step` returns `-1`
