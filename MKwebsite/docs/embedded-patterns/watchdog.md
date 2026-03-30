# Watchdog Supervision Pattern

## Pattern Analysis & Test Strategy

### What This Pattern Does
The `WatchdogSupervisor` class implements the Watchdog Supervision Pattern baseline, tracking successful watchdog kicks (`step("tick")` — incrementing `processed`) and missed kicks (`step("fault")` — incrementing `faults`). A missed kick in real systems triggers a hardware reset; the baseline only counts misses, returning the net supervision score. The pre-initialization guard returning `-1` models the requirement that the watchdog must be configured and started before any supervised entity can register.

### What to Test & How
- Supervisor activation: call `initialize()` and verify it returns `true`.
- Successful kick: `step("tick")` increments only `processed()`.
- Missed kick: `step("fault")` increments only `faults()`.
- Health score: apply `{"tick","tick","fault","tick"}` and assert `processed()==3`, `faults()==1`, return `==2`.
- Pre-init guard: `step("tick")` before `initialize()` returns `-1` with counters at `0`.
- Unknown event: `step("timeout")` leaves both counters at `0` and returns `0`.
- Console output: verify `[WATCHDOG_SUPERVISION_PATTERN] processed=3 faults=1`.

### How the Test Cases Were Developed
TC-01 through TC-03 cover each branch in `step`. TC-04 uses a mixed four-event sequence with net score `2` to confirm independent accumulation. The unknown event `"timeout"` in TC-06 was chosen deliberately — watchdog timeouts are a real concept, but the baseline tracks only kick events; confirming it is dropped ensures timeouts are not counted as misses. TC-05 tests the guard boundary, which in real watchdog systems prevents registering a supervised entity before the watchdog timer is running.

## Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Watchdog Supervision Pattern baseline implementation.
     */

    #include <array>
    #include <cstdint>
    #include <iostream>
    #include <string_view>

    class WatchdogSupervisor {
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
        WatchdogSupervisor core;
        core.initialize();

        constexpr std::array<std::string_view, 4> kEvents{"tick", "tick", "fault", "tick"};
        for (const auto event : kEvents) {
            core.step(event);
        }

        std::cout << "[WATCHDOG_SUPERVISION_PATTERN] processed=" << core.processed()
                  << " faults=" << core.faults() << "\n";
        return 0;
    }
    ```

=== "Example: Heartbeat"
    ```cpp
    /**
     * Watchdog Supervision Pattern example: Heartbeat.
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

        std::cout << "Watchdog Supervision Pattern | Heartbeat | total=" << total
                  << " | module=WatchdogSupervisor\n";
        return 0;
    }
    ```

=== "Example: Safety Loop"
    ```cpp
    /**
     * Watchdog Supervision Pattern example: Safety Loop.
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

        std::cout << "Watchdog Supervision Pattern | Safety Loop | total=" << total
                  << " | module=WatchdogSupervisor\n";
        return 0;
    }
    ```

=== "Example: Task Monitor"
    ```cpp
    /**
     * Watchdog Supervision Pattern example: Task Monitor.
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

        std::cout << "Watchdog Supervision Pattern | Task Monitor | total=" << total
                  << " | module=WatchdogSupervisor\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Watchdog Supervision Pattern example: 1.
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

        std::cout << "Watchdog Supervision Pattern | 1 | total=" << total
                  << " | module=WatchdogSupervisor\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Watchdog Supervision Pattern example: 2.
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

        std::cout << "Watchdog Supervision Pattern | 2 | total=" << total
                  << " | module=WatchdogSupervisor\n";
        return 0;
    }
    ```

## Test Plan

## Overview
Implements the Watchdog Supervision Pattern baseline via the `WatchdogSupervisor` class, which tracks serviced (processed) and missed (faults) watchdog kicks, returning a net supervision score, with a guard against pre-initialization use.

## Unit Under Test
- **File:** `watchdog.cpp`
- **Pattern:** Watchdog Supervision Pattern
- **Key Types/Functions:** `WatchdogSupervisor`, `WatchdogSupervisor::initialize`, `WatchdogSupervisor::step`, `WatchdogSupervisor::processed`, `WatchdogSupervisor::faults`

## Test Cases

### TC-01: initialize() activates the supervisor
- **Given:** Default-constructed `WatchdogSupervisor`
- **When:** `initialize()` called
- **Then:** Returns `true`

### TC-02: Tick event represents a successful watchdog kick
- **Given:** Initialized `WatchdogSupervisor`
- **When:** `step("tick")` called once
- **Then:** `processed() == 1`, `faults() == 0`

### TC-03: Fault event models a missed watchdog service
- **Given:** Initialized `WatchdogSupervisor`
- **When:** `step("fault")` called once
- **Then:** `faults() == 1`, `processed() == 0`

### TC-04: Canonical mixed sequence produces correct watchdog health
- **Given:** Initialized `WatchdogSupervisor`
- **When:** `{"tick", "tick", "fault", "tick"}` processed
- **Then:** `processed() == 3`, `faults() == 1`, net `== 2`

### TC-05: step before initialize returns -1
- **Given:** Uninitialized `WatchdogSupervisor`
- **When:** `step("tick")` called
- **Then:** Returns `-1`; counters remain `0`

### TC-06: Unknown event is ignored
- **Given:** Initialized `WatchdogSupervisor`
- **When:** `step("timeout")` called
- **Then:** Both counters remain `0`, returns `0`

## Edge Cases
- Real watchdogs trigger a system reset if not serviced within a window; the baseline only counts misses
- Multiple faults in succession indicate a hung or crashed task; net score goes negative
- `initialize()` twice must be idempotent

## Expected Outputs / Assertions
- After canonical sequence: `processed() == 3`, `faults() == 1`
- Console output: `[WATCHDOG_SUPERVISION_PATTERN] processed=3 faults=1`
- Uninitialized `step` returns `-1`
