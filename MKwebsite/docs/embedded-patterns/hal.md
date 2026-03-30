# Hardware Abstraction Layer

## Pattern Analysis & Test Strategy

### What This Pattern Does
The `HalAdapter` class implements the Hardware Abstraction Layer baseline, providing a uniform `initialize/step` interface that peripheral-specific HAL implementations must satisfy. `step("tick")` models a successful peripheral read/write operation (incrementing `processed`), `step("fault")` models a peripheral error or timeout (incrementing `faults`), and the pre-initialization guard returns `-1` if `step` is called before `initialize`. This contract ensures that no hardware register access is attempted before the peripheral is configured.

### What to Test & How
- Lifecycle gate: call `initialize()` and verify it returns `true`.
- Successful operation path: `step("tick")` increments only `processed()`.
- Error path: `step("fault")` increments only `faults()`.
- Accumulation: apply `{"tick","tick","fault","tick"}` and assert `processed()==3`, `faults()==1`, return `==2`.
- Pre-init guard: `step("tick")` before `initialize()` returns `-1` with counters at `0`.
- Unknown peripheral event: `step("irq")` leaves both counters at `0` and returns `0`.
- Console output: verify `[HARDWARE_ABSTRACTION_LAYER] processed=3 faults=1`.

### How the Test Cases Were Developed
TC-01 through TC-03 each exercise one branch in `step` (guard / tick / fault). TC-04 uses a mixed four-event sequence to confirm independent accumulation with net score `2`. The unknown event `"irq"` in TC-06 was chosen because IRQs are a real HAL concept; confirming it is silently dropped ensures the HAL does not accidentally process hardware interrupt events as tick or fault events. TC-05 confirms the guard condition, which is critical for preventing uninitialized peripheral access.

## Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Hardware Abstraction Layer baseline implementation.
     */

    #include <array>
    #include <cstdint>
    #include <iostream>
    #include <string_view>

    class HalAdapter {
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
        HalAdapter core;
        core.initialize();

        constexpr std::array<std::string_view, 4> kEvents{"tick", "tick", "fault", "tick"};
        for (const auto event : kEvents) {
            core.step(event);
        }

        std::cout << "[HARDWARE_ABSTRACTION_LAYER] processed=" << core.processed()
                  << " faults=" << core.faults() << "\n";
        return 0;
    }
    ```

=== "Example: ADC HAL"
    ```cpp
    /**
     * Hardware Abstraction Layer example: Adc Hal.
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

        std::cout << "Hardware Abstraction Layer | Adc Hal | total=" << total
                  << " | module=HalAdapter\n";
        return 0;
    }
    ```

=== "Example: I2C HAL"
    ```cpp
    /**
     * Hardware Abstraction Layer example: I2c Hal.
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

        std::cout << "Hardware Abstraction Layer | I2c Hal | total=" << total
                  << " | module=HalAdapter\n";
        return 0;
    }
    ```

=== "Example: SPI HAL"
    ```cpp
    /**
     * Hardware Abstraction Layer example: Spi Hal.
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

        std::cout << "Hardware Abstraction Layer | Spi Hal | total=" << total
                  << " | module=HalAdapter\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Hardware Abstraction Layer example: 1.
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

        std::cout << "Hardware Abstraction Layer | 1 | total=" << total
                  << " | module=HalAdapter\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Hardware Abstraction Layer example: 2.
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

        std::cout << "Hardware Abstraction Layer | 2 | total=" << total
                  << " | module=HalAdapter\n";
        return 0;
    }
    ```

## Test Plan

## Overview
Implements the Hardware Abstraction Layer (HAL) baseline via the `HalAdapter` class, providing a standard initialize/step lifecycle that hardware abstraction adapters must implement, with a guard against pre-initialization use.

## Unit Under Test
- **File:** `hal.cpp`
- **Pattern:** Hardware Abstraction Layer
- **Key Types/Functions:** `HalAdapter`, `HalAdapter::initialize`, `HalAdapter::step`, `HalAdapter::processed`, `HalAdapter::faults`

## Test Cases

### TC-01: initialize() enables the adapter
- **Given:** Default-constructed `HalAdapter`
- **When:** `initialize()` called
- **Then:** Returns `true`

### TC-02: Tick event increments processed counter
- **Given:** Initialized `HalAdapter`
- **When:** `step("tick")` called once
- **Then:** `processed() == 1`, `faults() == 0`

### TC-03: Fault event increments fault counter
- **Given:** Initialized `HalAdapter`
- **When:** `step("fault")` called once
- **Then:** `faults() == 1`, `processed() == 0`

### TC-04: Canonical event sequence produces correct counts
- **Given:** Initialized `HalAdapter`
- **When:** `{"tick", "tick", "fault", "tick"}` processed
- **Then:** `processed() == 3`, `faults() == 1`, net score `== 2`

### TC-05: step before initialize returns -1
- **Given:** Uninitialized `HalAdapter`
- **When:** `step("tick")` called
- **Then:** Returns `-1`; counters remain at `0`

### TC-06: Unknown peripheral event is silently ignored
- **Given:** Initialized `HalAdapter`
- **When:** `step("irq")` called
- **Then:** Both counters unchanged at `0`, returns `0`

## Edge Cases
- HAL adapters may be shared across multiple peripheral drivers; the baseline does not model reentrancy
- `initialize()` twice must be idempotent; counters must not reset
- In a real HAL, `step` would invoke actual hardware register writes; this baseline only tracks counts

## Expected Outputs / Assertions
- After canonical sequence: `processed() == 3`, `faults() == 1`
- Console output: `[HARDWARE_ABSTRACTION_LAYER] processed=3 faults=1`
- Uninitialized `step` returns `-1`
