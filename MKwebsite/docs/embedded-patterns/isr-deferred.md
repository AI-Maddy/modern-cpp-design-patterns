# ISR Deferred Work Pattern

## Pattern Analysis & Test Strategy

### What This Pattern Does
The `DeferredQueue` class implements the ISR Deferred Work Pattern baseline, separating fast ISR top-half work from heavier bottom-half processing. `step("tick")` models a deferred work item successfully processed (incrementing `processed`), while `step("fault")` models a failed deferred item — e.g., a queue overflow or processing error (incrementing `faults`). The pre-initialization guard returning `-1` models the requirement that the deferred queue must be allocated before the ISR can start posting items.

### What to Test & How
- Queue readiness: call `initialize()` and verify it returns `true`.
- Successful deferred item: `step("tick")` increments only `processed()`.
- Failed deferred item: `step("fault")` increments only `faults()`.
- Accumulation: apply `{"tick","tick","fault","tick"}` and assert `processed()==3`, `faults()==1`, return `==2`.
- Pre-init guard: `step("tick")` before `initialize()` returns `-1` with counters at `0`.
- Unknown event: `step("defer")` leaves both counters at `0` and returns `0`.
- Console output: verify `[ISR_DEFERRED_WORK_PATTERN] processed=3 faults=1`.

### How the Test Cases Were Developed
TC-01 through TC-03 cover each code branch in `step`. TC-04 uses a four-event mixed sequence confirming independent counter accumulation with net `2`. The unknown event `"defer"` in TC-06 was chosen deliberately — it is semantically related to deferred work but must not be handled as a registered event. TC-05 tests the pre-initialization guard boundary, which in real ISR deferred systems prevents posting to a null queue pointer.

## Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Isr Deferred Work Pattern baseline implementation.
     */

    #include <array>
    #include <cstdint>
    #include <iostream>
    #include <string_view>

    class DeferredQueue {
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
        DeferredQueue core;
        core.initialize();

        constexpr std::array<std::string_view, 4> kEvents{"tick", "tick", "fault", "tick"};
        for (const auto event : kEvents) {
            core.step(event);
        }

        std::cout << "[ISR_DEFERRED_WORK_PATTERN] processed=" << core.processed()
                  << " faults=" << core.faults() << "\n";
        return 0;
    }
    ```

=== "Example: GPIO Debounce"
    ```cpp
    /**
     * Isr Deferred Work Pattern example: Gpio Debounce.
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

        std::cout << "Isr Deferred Work Pattern | Gpio Debounce | total=" << total
                  << " | module=DeferredQueue\n";
        return 0;
    }
    ```

=== "Example: SPI DMA"
    ```cpp
    /**
     * Isr Deferred Work Pattern example: Spi Dma.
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

        std::cout << "Isr Deferred Work Pattern | Spi Dma | total=" << total
                  << " | module=DeferredQueue\n";
        return 0;
    }
    ```

=== "Example: UART Bottom Half"
    ```cpp
    /**
     * Isr Deferred Work Pattern example: Uart Bottom Half.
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

        std::cout << "Isr Deferred Work Pattern | Uart Bottom Half | total=" << total
                  << " | module=DeferredQueue\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Isr Deferred Work Pattern example: 1.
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

        std::cout << "Isr Deferred Work Pattern | 1 | total=" << total
                  << " | module=DeferredQueue\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Isr Deferred Work Pattern example: 2.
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

        std::cout << "Isr Deferred Work Pattern | 2 | total=" << total
                  << " | module=DeferredQueue\n";
        return 0;
    }
    ```

## Test Plan

## Overview
Implements the ISR Deferred Work Pattern baseline via the `DeferredQueue` class, which separates fast ISR context from slower deferred work by tracking processed items and faults, guarding against pre-initialization use.

## Unit Under Test
- **File:** `isr-deferred.cpp`
- **Pattern:** ISR Deferred Work Pattern
- **Key Types/Functions:** `DeferredQueue`, `DeferredQueue::initialize`, `DeferredQueue::step`, `DeferredQueue::processed`, `DeferredQueue::faults`

## Test Cases

### TC-01: initialize() readies the deferred queue
- **Given:** Default-constructed `DeferredQueue`
- **When:** `initialize()` called
- **Then:** Returns `true`

### TC-02: Tick event represents a deferred work item processed
- **Given:** Initialized `DeferredQueue`
- **When:** `step("tick")` called once
- **Then:** `processed() == 1`, `faults() == 0`

### TC-03: Fault event represents a failed deferred item
- **Given:** Initialized `DeferredQueue`
- **When:** `step("fault")` called once
- **Then:** `faults() == 1`, `processed() == 0`

### TC-04: Mixed sequence produces correct net score
- **Given:** Initialized `DeferredQueue`
- **When:** Events `{"tick", "tick", "fault", "tick"}` processed
- **Then:** `processed() == 3`, `faults() == 1`, net `== 2`

### TC-05: step before initialize returns -1
- **Given:** Uninitialized `DeferredQueue`
- **When:** `step("tick")` called
- **Then:** Returns `-1`; counters remain `0`

### TC-06: Unknown event is silently dropped
- **Given:** Initialized `DeferredQueue`
- **When:** `step("defer")` called
- **Then:** Both counters remain `0`, returns `0`

## Edge Cases
- ISR deferred work queues are populated from interrupt context; the baseline does not model the ISR-to-queue handoff
- A full deferred queue would drop items; the baseline does not enforce capacity limits
- `initialize()` called twice must be idempotent; counters must not reset

## Expected Outputs / Assertions
- After canonical sequence: `processed() == 3`, `faults() == 1`
- Console output: `[ISR_DEFERRED_WORK_PATTERN] processed=3 faults=1`
- Pre-init `step` returns `-1`
