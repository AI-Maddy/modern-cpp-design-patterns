# :material-layers-outline: Hardware Abstraction Layer

<div class="grid cards" markdown>
- :material-lightbulb-on: **Intuition** — Hide all hardware register access behind a portable interface so the application compiles and tests on any target including the host PC.
- :material-vector-polyline: **Structure** — `HAL_Interface` abstract layer; `STM32_HAL` and `NXP_HAL` concrete implementations; Application only sees the interface.
- :material-alert: **Pitfall** — A leaky HAL that exposes platform-specific types (e.g., `SPI_HandleTypeDef*`) in the interface header defeats portability and contaminates application code.
- :material-check-circle: **Use When** — Targeting multiple MCU families, enabling host-based unit testing, or satisfying AUTOSAR/MISRA portability requirements.
</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    A Hardware Abstraction Layer defines a stable, platform-independent interface for all hardware interactions. Every hardware register access, DMA setup, and interrupt configuration lives behind a concrete HAL implementation. The application calls only the abstract interface and is therefore fully portable — it can be compiled and unit-tested on a Linux or Windows host without any MCU hardware.

!!! success "Embedded Context"
    AUTOSAR MCAL (Microcontroller Abstraction Layer) is the automotive industry standard HAL — it defines APIs for SPI, I2C, CAN, ADC, and GPIO that are implemented by each MCU vendor (NXP, Infineon, Renesas). Zephyr RTOS uses a device tree driver model that is architecturally a HAL. Medical device firmware (IEC 62304) mandates separation of hardware-specific and application code, which HAL directly enables. In practice, any firmware that must pass MISRA-C:2012 and support multiple board revisions benefits from a well-defined HAL boundary.

## :material-vector-polyline: Structure

```mermaid
classDiagram
    class HAL_Interface {
        <<interface>>
        +init() bool
        +read(reg, val) int
        +write(reg, val) int
        +deinit() void
    }
    class STM32_HAL {
        -spi_ SPI_HandleTypeDef
        +init() bool
        +read(reg, val) int
        +write(reg, val) int
        +deinit() void
    }
    class NXP_HAL {
        -lpspi_ LPSPI_Type
        +init() bool
        +read(reg, val) int
        +write(reg, val) int
        +deinit() void
    }
    class Application {
        -hal_ HAL_Interface&
        +run() void
    }
    HAL_Interface <|-- STM32_HAL
    HAL_Interface <|-- NXP_HAL
    Application --> HAL_Interface
```

## :material-book-open-variant: Pattern Analysis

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

## :material-code-tags: Implementation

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

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **Leaky abstraction**: including `stm32f4xx_hal.h` or `fsl_spi.h` in the HAL interface header exposes platform types to all callers, defeating portability and breaking host-based unit tests. The interface header must contain only standard C++ types.
    - **HAL that wraps but does not abstract**: a HAL that is a one-to-one thin wrapper around vendor SDK calls (e.g., `hal_spi_write(x)` calls `HAL_SPI_Transmit(x)`) provides no benefit over calling the SDK directly. A real HAL translates between the application's semantic operations and the hardware's register-level operations.
    - **Not mocking the HAL in tests**: if unit tests for application code compile in the real HAL implementation, they require hardware to run. The test build must substitute a mock or stub HAL that records calls and returns scripted values.

!!! danger "Safety Risk"
    A HAL that does not report peripheral errors (e.g., SPI timeout, I2C NACK) to the application creates silent failures. If the temperature sensor read returns stale data after an I2C bus lockup, the thermal protection algorithm uses an old value and fails to trigger a shutdown at the actual critical temperature. Every HAL `read()` and `write()` must return a status code, and callers must check it.

## :material-flask: Test Plan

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

## :material-help-circle: Flashcards

???+ question "What is the Hardware Abstraction Layer and why is it important in embedded systems?"
    A HAL defines a platform-independent interface for all hardware interactions. It separates what the application wants to do (read a temperature sensor) from how the hardware does it (SPI transaction to a specific register at a specific address). Without a HAL, application code is tightly coupled to one MCU family and cannot be unit-tested without physical hardware.

???+ question "What are the real-time / memory constraints addressed by HAL?"
    The HAL interface itself is zero-cost if implemented as inlined functions or CRTP; virtual dispatch adds one indirect call per operation. Memory: HAL state is typically stored in a driver struct; no heap allocation. The HAL must not introduce non-deterministic latency — `read()` and `write()` must have bounded WCET, which means no internal retries or busy-waits beyond a specified timeout.

???+ question "How is HAL implemented in an RTOS environment?"
    The HAL interface header lives in a platform-independent `include/` directory. Each target platform has its own `src/hal/stm32/` or `src/hal/nxp/` implementation directory. The RTOS build system selects the correct implementation at compile time via CMake target aliases or Zephyr Kconfig. For unit testing, a `src/hal/mock/` directory provides a googletest mock implementation with `EXPECT_CALL` stubs.

???+ question "What safety considerations apply to HAL?"
    (1) Every HAL function must return a status code — never void for operations that can fail. (2) The HAL must implement timeout detection for all blocking operations to prevent infinite hangs. (3) For ASIL-B and above, the HAL must provide end-to-end CRC verification for SPI/I2C reads to detect corrupted sensor data. (4) HAL documentation must specify the maximum blocking time for each function to enable WCET analysis.

## :material-clipboard-check: Self Test

=== "Question 1"
    You are writing a unit test for a temperature controller algorithm. The algorithm calls `hal.read(TEMP_REG, &value)`. How do you test the alarm trigger at 85°C without physical hardware?

=== "Answer 1"
    Inject a mock HAL (e.g., using GoogleMock) into the temperature controller. Configure the mock to return `TEMP_REG = 8500` (85°C in millidegrees) on the third call and assert that `alarm_triggered()` returns `true` after that call. This tests the application logic in complete isolation — no hardware, no RTOS, no build dependencies on STM32 or NXP SDKs.

=== "Question 2"
    Your HAL `write()` function calls `HAL_SPI_Transmit()` with a 10 ms timeout. A safety reviewer flags this as a potential 10 ms blocking period in the calling task. How do you address this concern?

=== "Answer 2"
    Replace the blocking `HAL_SPI_Transmit` with an interrupt-driven or DMA-driven transfer. The HAL `write()` initiates the DMA transfer, posts a semaphore or task notification, and returns immediately. The caller optionally waits on the semaphore with a configurable timeout. This bounds the caller's blocking time to the semaphore wait timeout (configurable), not the hardware transfer time, and allows the RTOS scheduler to run other tasks during the transfer.

## :material-check-circle: Summary

- HAL separates application logic from hardware register access, enabling portability and host-based unit testing.
- The HAL interface header must contain only standard C++ types — no vendor SDK types allowed.
- Every HAL function must return a status code; callers must always check it.
- **Embedded tip:** Use compile-time HAL selection via CMake `INTERFACE` targets or Zephyr Kconfig. The `hal_mock` target links GoogleMock stubs for host tests; the `hal_stm32` target links real STM32 HAL for firmware builds — zero application code changes required.
