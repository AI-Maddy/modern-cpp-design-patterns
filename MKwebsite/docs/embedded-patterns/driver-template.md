# :material-chip: Driver Template Pattern

<div class="grid cards" markdown>
- :material-lightbulb-on: **Intuition** — Define a fixed lifecycle (init/read/write/deinit) as an interface; concrete drivers fill in platform-specific register access without changing the caller.
- :material-vector-polyline: **Structure** — Abstract `DriverInterface` declares the lifecycle; `ConcreteDriver` implements it with hardware-specific code.
- :material-alert: **Pitfall** — Virtual dispatch in a driver called from an ISR adds non-deterministic latency; prefer CRTP or policy-based templates for zero-overhead abstraction.
- :material-check-circle: **Use When** — Supporting multiple hardware variants (STM32/NXP/Renesas) of the same peripheral with a single application layer.
</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    The Driver Template pattern defines a standard lifecycle interface for all hardware drivers: `init()` configures the peripheral and claims resources, `read()`/`write()` transfer data, and `deinit()` releases resources. Concrete drivers implement only the platform-specific register access behind this stable contract, letting the application layer remain portable.

!!! success "Embedded Context"
    Used in automotive BSPs (Board Support Packages) to support multiple MCU families: the same AUTOSAR-style MCAL interface (SPI, I2C, ADC, CAN) is implemented by STM32, NXP S32K, and Infineon AURIX concrete drivers. Medical device firmware uses driver templates to swap hardware between development kits and production boards without touching application code. RTOS middleware (e.g., Zephyr device tree drivers) is built entirely on this principle.

## :material-vector-polyline: Structure

```mermaid
classDiagram
    class DriverInterface {
        <<interface>>
        +init() bool
        +read(buf, len) int
        +write(buf, len) int
        +deinit() void
    }
    class ConcreteDriverA {
        -reg_base_ uint32_t
        +init() bool
        +read(buf, len) int
        +write(buf, len) int
        +deinit() void
    }
    class ConcreteDriverB {
        -spi_handle_ SPI_HandleTypeDef
        +init() bool
        +read(buf, len) int
        +write(buf, len) int
        +deinit() void
    }
    class Application {
        -driver_ DriverInterface&
        +run() void
    }
    DriverInterface <|-- ConcreteDriverA
    DriverInterface <|-- ConcreteDriverB
    Application --> DriverInterface
```

## :material-book-open-variant: Pattern Analysis

### What This Pattern Does
The `DriverTemplate` class implements the Driver Template Pattern baseline, providing a standardized hardware driver lifecycle contract: `initialize` must be called before `step`, and `step` routes incoming event strings to either the `processed` or `faults` counter. This models the mandatory `open → read/write → close` lifecycle that all hardware drivers are expected to follow in embedded systems. The `-1` sentinel from pre-initialized `step` calls enforces that no driver operation can proceed until hardware resources are allocated.

### What to Test & How
- Lifecycle contract: call `initialize()` first and verify it returns `true`; confirm subsequent `step` calls succeed.
- Event routing: verify `step("tick")` increments only `processed()` and `step("fault")` increments only `faults()`.
- Net score: apply `{"tick","tick","fault","tick"}` and assert `processed()==3`, `faults()==1`, return `==2`.
- Guard enforcement: call `step("tick")` before `initialize()` and assert return `-1` with counters at `0`.
- Unknown event: call `step("reset")` and verify both counters remain `0` with return `0`.
- Console output: verify `[DRIVER_TEMPLATE_PATTERN] processed=3 faults=1`.

### How the Test Cases Were Developed
TC-01 through TC-03 map directly to the three code branches (pre-init guard / tick / fault). TC-04 verifies independent counter accumulation with a mixed four-event sequence producing net score `2`. The unknown event in TC-06 is `"reset"`, which is a real driver operation concept, chosen to confirm the template does not accidentally handle hardware-sounding strings beyond `"tick"` and `"fault"`. TC-05 confirms the guard boundary — critical for ensuring no driver function executes against uninitialized hardware state.

## :material-code-tags: Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Driver Template Pattern baseline implementation.
     */

    #include <array>
    #include <cstdint>
    #include <iostream>
    #include <string_view>

    class DriverTemplate {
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
        DriverTemplate core;
        core.initialize();

        constexpr std::array<std::string_view, 4> kEvents{"tick", "tick", "fault", "tick"};
        for (const auto event : kEvents) {
            core.step(event);
        }

        std::cout << "[DRIVER_TEMPLATE_PATTERN] processed=" << core.processed()
                  << " faults=" << core.faults() << "\n";
        return 0;
    }
    ```

=== "Example: ADC Driver"
    ```cpp
    /**
     * Driver Template Pattern example: Adc Driver.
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

        std::cout << "Driver Template Pattern | Adc Driver | total=" << total
                  << " | module=DriverTemplate\n";
        return 0;
    }
    ```

=== "Example: Timer Driver"
    ```cpp
    /**
     * Driver Template Pattern example: Timer Driver.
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

        std::cout << "Driver Template Pattern | Timer Driver | total=" << total
                  << " | module=DriverTemplate\n";
        return 0;
    }
    ```

=== "Example: UART Driver"
    ```cpp
    /**
     * Driver Template Pattern example: Uart Driver.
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

        std::cout << "Driver Template Pattern | Uart Driver | total=" << total
                  << " | module=DriverTemplate\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Driver Template Pattern example: 1.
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

        std::cout << "Driver Template Pattern | 1 | total=" << total
                  << " | module=DriverTemplate\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Driver Template Pattern example: 2.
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

        std::cout << "Driver Template Pattern | 2 | total=" << total
                  << " | module=DriverTemplate\n";
        return 0;
    }
    ```

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **Virtual dispatch in ISR context**: if the driver interface uses virtual functions and the ISR calls `read()` through a base pointer, the vtable lookup adds non-deterministic latency. Use CRTP (`template<class Derived> class DriverBase`) or `if constexpr` policies for zero-overhead static dispatch.
    - **Skipping `deinit()` on error paths**: if `init()` succeeds but a later configuration step fails, `deinit()` must still be called to release clocks, DMA channels, and GPIO pins. RAII wrappers around the driver lifecycle prevent resource leaks.
    - **Assuming `init()` is idempotent**: some hardware peripherals (e.g., USB PHY) require a full reset sequence between `deinit()` and `init()` calls; calling `init()` twice without an intervening `deinit()` can leave hardware in an undefined state.

!!! danger "Safety Risk"
    In an ISO 26262 ASIL-B brake system, a SPI driver `init()` failure that is silently ignored (return value not checked) means the pressure sensor is never configured. Subsequent `read()` calls return stale or zero data. The ABS controller interprets zero pressure as "no braking force applied" and commands maximum pressure, causing unintended hard braking. Always propagate `init()` return values to the fault manager and enter a safe state on driver initialization failure.

## :material-flask: Test Plan

## Overview
Implements the Driver Template Pattern baseline via the `DriverTemplate` class, providing a standard lifecycle (initialize / step / query) that all hardware drivers are expected to implement, with guards against pre-initialization use.

## Unit Under Test
- **File:** `driver-template.cpp`
- **Pattern:** Driver Template Pattern
- **Key Types/Functions:** `DriverTemplate`, `DriverTemplate::initialize`, `DriverTemplate::step`, `DriverTemplate::processed`, `DriverTemplate::faults`

## Test Cases

### TC-01: initialize() succeeds on first call
- **Given:** Default-constructed `DriverTemplate`
- **When:** `initialize()` called
- **Then:** Returns `true`

### TC-02: Tick event increments processed counter
- **Given:** Initialized `DriverTemplate`
- **When:** `step("tick")` called once
- **Then:** `processed() == 1`, `faults() == 0`

### TC-03: Fault event increments fault counter only
- **Given:** Initialized `DriverTemplate`
- **When:** `step("fault")` called
- **Then:** `faults() == 1`, `processed() == 0`

### TC-04: Canonical sequence produces correct state
- **Given:** Initialized `DriverTemplate`
- **When:** Events `{"tick", "tick", "fault", "tick"}` processed
- **Then:** `processed() == 3`, `faults() == 1`, net score `== 2`

### TC-05: step before initialize returns -1
- **Given:** Uninitialized `DriverTemplate`
- **When:** `step("tick")` called
- **Then:** Returns `-1`; both counters remain `0`

### TC-06: Unrecognized event is silently ignored
- **Given:** Initialized `DriverTemplate`
- **When:** `step("reset")` called
- **Then:** `processed() == 0`, `faults() == 0`, returns `0`

## Edge Cases
- Driver implementations extending this template must call `initialize()` before `step`
- `initialize()` called twice must be idempotent
- Event matching is case-sensitive: `"Tick"` is not handled

## Expected Outputs / Assertions
- After canonical sequence: `processed() == 3`, `faults() == 1`
- Console output: `[DRIVER_TEMPLATE_PATTERN] processed=3 faults=1`
- Pre-init `step` returns `-1`

## :material-help-circle: Flashcards

???+ question "What is the Driver Template pattern and why is it important in embedded systems?"
    The Driver Template pattern defines a portable hardware driver contract (init/read/write/deinit lifecycle) as an abstract interface, allowing the application to use any peripheral through a consistent API regardless of the underlying MCU family. This is critical for embedded systems that must run on multiple hardware platforms (development kits, pre-production boards, final SoC) without application-layer changes.

???+ question "What are the real-time / memory constraints addressed by Driver Template?"
    Memory: driver state should be stored in a statically allocated struct rather than a dynamically allocated object. Real-time: the `read()` and `write()` operations must have bounded WCET; avoid virtual dispatch in interrupt context (use CRTP for zero-overhead static polymorphism). The `init()` function may be called only at startup and can be slower; it must complete before any RTOS task that uses the driver is created.

???+ question "How is Driver Template implemented in an RTOS environment?"
    Implement the interface as a C++ abstract base class with pure virtual functions for `init`, `read`, `write`, `deinit`. Inject the concrete driver into each RTOS task's constructor via dependency injection. Protect shared driver state with a mutex in multi-task scenarios. Alternatively, use Zephyr's device driver model which provides a C-based function pointer table that serves the same purpose.

???+ question "What safety considerations apply to Driver Template?"
    (1) All `init()` failures must be propagated to the fault manager; never swallow error codes. (2) `read()` and `write()` must validate output buffer lengths to prevent buffer overflows. (3) For ASIL-B and above, the driver must implement diagnostic coverage — e.g., a read-back-verify after every SPI write. (4) The driver interface must specify memory ownership: does `read()` fill a caller-provided buffer (safer) or return a pointer into an internal buffer (requires careful lifetime management)?

## :material-clipboard-check: Self Test

=== "Question 1"
    Your firmware supports three MCU families. You define a `SpiDriver` interface with virtual `init/read/write/deinit`. A colleague notes that `read()` is called from a 10 µs period DMA completion ISR. What problem arises and how do you solve it?

=== "Answer 1"
    Virtual dispatch in an ISR adds the cost of a vtable pointer dereference plus an indirect function call — typically 3–5 extra cycles on Cortex-M4, but with potential pipeline flush penalties. More critically, the pointer dereference is not guaranteed to be in I-Cache on first access, adding unpredictable latency. Fix: use CRTP so the concrete driver type is resolved at compile time, producing a direct call with zero overhead. Alternatively, use `[[gnu::always_inline]]` on the hot path and profile with a logic analyzer to verify WCET.

=== "Question 2"
    Your STM32 UART driver `init()` enables the USART clock, configures GPIO pins, and registers the DMA. `deinit()` reverses all of this. During factory test mode the driver is re-initialized 1000 times. What failure mode should you test for?

=== "Answer 2"
    Resource leakage: each `init()` call should not consume an additional DMA stream handle or clock enable count. Verify that after 1000 init/deinit cycles the peripheral is in exactly the same state as after a single cycle — check the RCC clock enable bits, DMA handle validity, and GPIO alternate function configuration. Also verify that `faults()` (or your error counter equivalent) does not increment, indicating the driver `deinit()` fully reverses all side effects.

## :material-check-circle: Summary

- Driver Template enforces a consistent init/read/write/deinit lifecycle that makes drivers portable across MCU families.
- Use CRTP instead of virtual functions for driver interfaces called from ISR or real-time paths.
- Always propagate `init()` return values — a silent failure prevents any subsequent operation from working correctly.
- **Embedded tip:** Place the driver interface in a separate `include/` header with no platform-specific includes; put all hardware register accesses in the `src/platform/` concrete implementation. This boundary enables host-based unit testing of all application logic without any MCU hardware.
