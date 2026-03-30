# Interrupt-Driven Pattern

## Pattern Analysis & Test Strategy

### What This Pattern Does
The `InterruptChannel` class implements the Interrupt Driven Pattern baseline, modeling a single interrupt channel that can be armed (`initialize`), serviced (`step("tick")` — incrementing `processed`), or report a spurious/unhandled interrupt (`step("fault")` — incrementing `faults`). The pre-initialization guard returning `-1` models the requirement that an interrupt vector must be registered and the peripheral must be configured before any interrupt can be handled. The net score reflects interrupt handling reliability.

### What to Test & How
- Arming: call `initialize()` and verify it returns `true`.
- Handled interrupt: `step("tick")` increments only `processed()`.
- Spurious interrupt: `step("fault")` increments only `faults()`.
- Accumulation: apply `{"tick","tick","fault","tick"}` and assert `processed()==3`, `faults()==1`, return `==2`.
- Pre-arm guard: `step("tick")` before `initialize()` returns `-1` with counters at `0`.
- Unknown event: `step("nmi")` leaves both counters at `0` and returns `0`.
- Console output: verify `[INTERRUPT_DRIVEN_PATTERN] processed=3 faults=1`.

### How the Test Cases Were Developed
TC-01 through TC-03 cover each branch in `step`. TC-04 uses a mixed sequence producing net score `2`, verifying independent accumulation. The unknown event `"nmi"` in TC-06 was chosen because NMI (Non-Maskable Interrupt) is a real interrupt concept; confirming it is dropped ensures the channel does not conflate domain-adjacent event strings with registered events. TC-05 tests the pre-arm boundary — in real systems, handling an interrupt before the vector is registered leads to undefined behavior.

## Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Interrupt Driven Pattern baseline implementation.
     */

    #include <array>
    #include <cstdint>
    #include <iostream>
    #include <string_view>

    class InterruptChannel {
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
        InterruptChannel core;
        core.initialize();

        constexpr std::array<std::string_view, 4> kEvents{"tick", "tick", "fault", "tick"};
        for (const auto event : kEvents) {
            core.step(event);
        }

        std::cout << "[INTERRUPT_DRIVEN_PATTERN] processed=" << core.processed()
                  << " faults=" << core.faults() << "\n";
        return 0;
    }
    ```

=== "Example: CAN RX"
    ```cpp
    /**
     * Interrupt Driven Pattern example: Can Rx.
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

        std::cout << "Interrupt Driven Pattern | Can Rx | total=" << total
                  << " | module=InterruptChannel\n";
        return 0;
    }
    ```

=== "Example: GPIO Button"
    ```cpp
    /**
     * Interrupt Driven Pattern example: Gpio Button.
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

        std::cout << "Interrupt Driven Pattern | Gpio Button | total=" << total
                  << " | module=InterruptChannel\n";
        return 0;
    }
    ```

=== "Example: UART RX"
    ```cpp
    /**
     * Interrupt Driven Pattern example: Uart Rx.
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

        std::cout << "Interrupt Driven Pattern | Uart Rx | total=" << total
                  << " | module=InterruptChannel\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Interrupt Driven Pattern example: 1.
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

        std::cout << "Interrupt Driven Pattern | 1 | total=" << total
                  << " | module=InterruptChannel\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Interrupt Driven Pattern example: 2.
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

        std::cout << "Interrupt Driven Pattern | 2 | total=" << total
                  << " | module=InterruptChannel\n";
        return 0;
    }
    ```

## Test Plan

## Overview
Implements the Interrupt Driven Pattern baseline via the `InterruptChannel` class, tracking processed interrupt ticks and fault events and returning a net count, with a guard against use before initialization.

## Unit Under Test
- **File:** `interrupt-driven.cpp`
- **Pattern:** Interrupt Driven Pattern
- **Key Types/Functions:** `InterruptChannel`, `InterruptChannel::initialize`, `InterruptChannel::step`, `InterruptChannel::processed`, `InterruptChannel::faults`

## Test Cases

### TC-01: initialize() arms the channel
- **Given:** Default-constructed `InterruptChannel`
- **When:** `initialize()` called
- **Then:** Returns `true`

### TC-02: Tick event simulates a handled interrupt
- **Given:** Initialized `InterruptChannel`
- **When:** `step("tick")` called once
- **Then:** `processed() == 1`, `faults() == 0`

### TC-03: Fault event models a spurious or unhandled interrupt
- **Given:** Initialized `InterruptChannel`
- **When:** `step("fault")` called once
- **Then:** `faults() == 1`, `processed() == 0`

### TC-04: Mixed sequence yields correct state
- **Given:** Initialized `InterruptChannel`
- **When:** `{"tick", "tick", "fault", "tick"}` processed
- **Then:** `processed() == 3`, `faults() == 1`, net `== 2`

### TC-05: step before initialize returns -1
- **Given:** Uninitialized `InterruptChannel`
- **When:** `step("tick")` called
- **Then:** Returns `-1`; counters remain `0`

### TC-06: Unknown event is ignored
- **Given:** Initialized `InterruptChannel`
- **When:** `step("nmi")` called
- **Then:** Both counters remain `0`, returns `0`

## Edge Cases
- Interrupt channels in real systems are re-entrant; the baseline does not model nested interrupts
- High-frequency tick streams should not overflow `int` counters
- `initialize()` called more than once must not reset previously recorded counts

## Expected Outputs / Assertions
- After canonical sequence: `processed() == 3`, `faults() == 1`
- Console output: `[INTERRUPT_DRIVEN_PATTERN] processed=3 faults=1`
- Pre-init `step` returns `-1`
