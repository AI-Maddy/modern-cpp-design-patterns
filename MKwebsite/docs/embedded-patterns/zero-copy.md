# Zero-Copy Pattern

## Pattern Analysis & Test Strategy

### What This Pattern Does
The `ZeroCopyPipe` class implements the Zero-Copy Pattern baseline, modeling a data transfer pipeline where data is passed by pointer or reference without copying. `step("tick")` models a successful zero-copy transfer (incrementing `processed`), and `step("fault")` models a failed or dropped transfer — e.g., ownership conflict or alignment error (incrementing `faults`). The net score reflects transfer reliability. The pre-initialization guard returning `-1` models the requirement that the pipe's shared memory region or DMA channel must be configured before any transfer.

### What to Test & How
- Pipe arming: call `initialize()` and verify it returns `true`.
- Successful transfer: `step("tick")` increments only `processed()`.
- Failed transfer: `step("fault")` increments only `faults()`.
- Accumulation: apply `{"tick","tick","fault","tick"}` and assert `processed()==3`, `faults()==1`, return `==2`.
- Pre-init guard: `step("tick")` before `initialize()` returns `-1` with counters at `0`.
- Unknown event: `step("copy")` leaves both counters at `0` and returns `0`.
- Console output: verify `[ZERO_COPY_PATTERN] processed=3 faults=1`.

### How the Test Cases Were Developed
TC-01 through TC-03 cover each branch in `step`. TC-04 uses a mixed four-event sequence with net score `2` confirming independent accumulation. The unknown event `"copy"` in TC-06 was chosen deliberately — it is the antithesis of zero-copy, and confirming it is silently dropped ensures the baseline does not conflate copy-based and zero-copy transfers. TC-05 tests the pre-init guard boundary, critical for preventing transfers before the shared memory region is mapped.

## Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Zero Copy Pattern baseline implementation.
     */

    #include <array>
    #include <cstdint>
    #include <iostream>
    #include <string_view>

    class ZeroCopyPipe {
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
        ZeroCopyPipe core;
        core.initialize();

        constexpr std::array<std::string_view, 4> kEvents{"tick", "tick", "fault", "tick"};
        for (const auto event : kEvents) {
            core.step(event);
        }

        std::cout << "[ZERO_COPY_PATTERN] processed=" << core.processed()
                  << " faults=" << core.faults() << "\n";
        return 0;
    }
    ```

=== "Example: DMA"
    ```cpp
    /**
     * Zero Copy Pattern example: Dma.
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

        std::cout << "Zero Copy Pattern | Dma | total=" << total
                  << " | module=ZeroCopyPipe\n";
        return 0;
    }
    ```

=== "Example: Logging"
    ```cpp
    /**
     * Zero Copy Pattern example: Logging.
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

        std::cout << "Zero Copy Pattern | Logging | total=" << total
                  << " | module=ZeroCopyPipe\n";
        return 0;
    }
    ```

=== "Example: Network Stack"
    ```cpp
    /**
     * Zero Copy Pattern example: Network Stack.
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

        std::cout << "Zero Copy Pattern | Network Stack | total=" << total
                  << " | module=ZeroCopyPipe\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Zero Copy Pattern example: 1.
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

        std::cout << "Zero Copy Pattern | 1 | total=" << total
                  << " | module=ZeroCopyPipe\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Zero Copy Pattern example: 2.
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

        std::cout << "Zero Copy Pattern | 2 | total=" << total
                  << " | module=ZeroCopyPipe\n";
        return 0;
    }
    ```

## Test Plan

## Overview
Implements the Zero-Copy Pattern baseline via the `ZeroCopyPipe` class, which tracks data transfers passed by reference or pointer (processed) and failed transfers (faults), returning a net score, with a guard against pre-initialization use.

## Unit Under Test
- **File:** `zero-copy.cpp`
- **Pattern:** Zero Copy Pattern
- **Key Types/Functions:** `ZeroCopyPipe`, `ZeroCopyPipe::initialize`, `ZeroCopyPipe::step`, `ZeroCopyPipe::processed`, `ZeroCopyPipe::faults`

## Test Cases

### TC-01: initialize() arms the pipe
- **Given:** Default-constructed `ZeroCopyPipe`
- **When:** `initialize()` called
- **Then:** Returns `true`

### TC-02: Tick event represents a successful zero-copy transfer
- **Given:** Initialized `ZeroCopyPipe`
- **When:** `step("tick")` called once
- **Then:** `processed() == 1`, `faults() == 0`

### TC-03: Fault event represents a failed or dropped transfer
- **Given:** Initialized `ZeroCopyPipe`
- **When:** `step("fault")` called once
- **Then:** `faults() == 1`, `processed() == 0`

### TC-04: Canonical mixed sequence produces correct pipe state
- **Given:** Initialized `ZeroCopyPipe`
- **When:** `{"tick", "tick", "fault", "tick"}` processed
- **Then:** `processed() == 3`, `faults() == 1`, net `== 2`

### TC-05: step before initialize returns -1
- **Given:** Uninitialized `ZeroCopyPipe`
- **When:** `step("tick")` called
- **Then:** Returns `-1`; counters remain `0`

### TC-06: Unknown event is silently ignored
- **Given:** Initialized `ZeroCopyPipe`
- **When:** `step("copy")` called
- **Then:** Both counters remain `0`, returns `0`

## Edge Cases
- Real zero-copy pipes avoid buffer duplication; the baseline only counts transfer events, not actual data movement
- Buffer ownership tracking (who owns the buffer after transfer) is not modeled in the baseline
- `initialize()` twice must be idempotent; counters must not reset

## Expected Outputs / Assertions
- After canonical sequence: `processed() == 3`, `faults() == 1`
- Console output: `[ZERO_COPY_PATTERN] processed=3 faults=1`
- Uninitialized `step` returns `-1`
