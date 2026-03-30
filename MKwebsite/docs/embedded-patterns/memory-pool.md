# Memory Pool Pattern

## Pattern Analysis & Test Strategy

### What This Pattern Does
The `MemoryPool` class implements the Memory Pool Pattern baseline, modeling a fixed-size block allocator. `step("tick")` represents a successful block allocation (incrementing `processed`) and `step("fault")` represents a failed allocation — pool exhausted or corrupt block (incrementing `faults`). The net score (`processed - faults`) reflects allocation health. The pre-initialization guard ensures the pool's internal free-list is set up before any allocation is attempted.

### What to Test & How
- Pool initialization: call `initialize()` and verify it returns `true`.
- Successful allocation: `step("tick")` increments only `processed()`.
- Failed allocation: `step("fault")` increments only `faults()`.
- Accumulation: apply `{"tick","tick","fault","tick"}` and assert `processed()==3`, `faults()==1`, return `==2`.
- Pre-init guard: `step("tick")` before `initialize()` returns `-1` with counters at `0`.
- Unknown event: `step("free")` leaves both counters at `0` and returns `0`.
- Console output: verify `[MEMORY_POOL_PATTERN] processed=3 faults=1`.

### How the Test Cases Were Developed
TC-01 through TC-03 cover each branch in `step`. TC-04 uses a mixed four-event sequence to verify independent counter accumulation with net score `2`. The unknown event `"free"` in TC-06 was chosen deliberately: a block deallocation (free) is a real pool operation concept, and confirming it is silently dropped ensures the baseline does not conflate allocation and deallocation events. TC-05 tests the guard condition at pool-initialization boundary, critical for preventing allocation from an uninitialized free-list.

## Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Memory Pool Pattern baseline implementation.
     */

    #include <array>
    #include <cstdint>
    #include <iostream>
    #include <string_view>

    class MemoryPool {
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
        MemoryPool core;
        core.initialize();

        constexpr std::array<std::string_view, 4> kEvents{"tick", "tick", "fault", "tick"};
        for (const auto event : kEvents) {
            core.step(event);
        }

        std::cout << "[MEMORY_POOL_PATTERN] processed=" << core.processed()
                  << " faults=" << core.faults() << "\n";
        return 0;
    }
    ```

=== "Example: BMS Logging"
    ```cpp
    /**
     * Memory Pool Pattern example: Bms Logging.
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

        std::cout << "Memory Pool Pattern | Bms Logging | total=" << total
                  << " | module=MemoryPool\n";
        return 0;
    }
    ```

=== "Example: Sensor Frame"
    ```cpp
    /**
     * Memory Pool Pattern example: Sensor Frame.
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

        std::cout << "Memory Pool Pattern | Sensor Frame | total=" << total
                  << " | module=MemoryPool\n";
        return 0;
    }
    ```

=== "Example: Telemetry Buffer"
    ```cpp
    /**
     * Memory Pool Pattern example: Telemetry Buffer.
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

        std::cout << "Memory Pool Pattern | Telemetry Buffer | total=" << total
                  << " | module=MemoryPool\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Memory Pool Pattern example: 1.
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

        std::cout << "Memory Pool Pattern | 1 | total=" << total
                  << " | module=MemoryPool\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Memory Pool Pattern example: 2.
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

        std::cout << "Memory Pool Pattern | 2 | total=" << total
                  << " | module=MemoryPool\n";
        return 0;
    }
    ```

## Test Plan

## Overview
Implements the Memory Pool Pattern baseline via the `MemoryPool` class, which tracks allocated (processed) and failed (faults) allocation events and returns a net count, with a guard against pre-initialization use.

## Unit Under Test
- **File:** `memory-pool.cpp`
- **Pattern:** Memory Pool Pattern
- **Key Types/Functions:** `MemoryPool`, `MemoryPool::initialize`, `MemoryPool::step`, `MemoryPool::processed`, `MemoryPool::faults`

## Test Cases

### TC-01: initialize() enables the pool
- **Given:** Default-constructed `MemoryPool`
- **When:** `initialize()` called
- **Then:** Returns `true`

### TC-02: Tick event models a successful allocation
- **Given:** Initialized `MemoryPool`
- **When:** `step("tick")` called once
- **Then:** `processed() == 1`, `faults() == 0`

### TC-03: Fault event models a failed allocation
- **Given:** Initialized `MemoryPool`
- **When:** `step("fault")` called once
- **Then:** `faults() == 1`, `processed() == 0`

### TC-04: Canonical mixed sequence yields correct state
- **Given:** Initialized `MemoryPool`
- **When:** `{"tick", "tick", "fault", "tick"}` processed
- **Then:** `processed() == 3`, `faults() == 1`, net score `== 2`

### TC-05: step before initialize returns -1
- **Given:** Uninitialized `MemoryPool`
- **When:** `step("tick")` called
- **Then:** Returns `-1`; counters remain `0`

### TC-06: Unrecognized event string is ignored
- **Given:** Initialized `MemoryPool`
- **When:** `step("free")` called
- **Then:** Both counters remain `0`, returns `0`

## Edge Cases
- Memory pool exhaustion (all blocks allocated) is not modeled in the baseline; only count tracking is present
- Continuous allocation without release would cause faults in a real pool; the baseline tracks them independently
- `initialize()` twice must not reset counters

## Expected Outputs / Assertions
- After canonical sequence: `processed() == 3`, `faults() == 1`
- Console output: `[MEMORY_POOL_PATTERN] processed=3 faults=1`
- Uninitialized `step` returns `-1`
