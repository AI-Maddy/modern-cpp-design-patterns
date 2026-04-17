# :material-lightning-bolt: Interrupt-Driven Pattern

<div class="grid cards" markdown>
- :material-lightbulb-on: **Intuition** — Let hardware signal the CPU when data is ready rather than having the CPU constantly poll, freeing cycles for productive work.
- :material-vector-polyline: **Structure** — Hardware interrupt → ISR clears flag and posts minimal data → main loop or task processes the data.
- :material-alert: **Pitfall** — Doing too much work in the ISR (parsing, logging, blocking) violates the "keep ISRs short" rule and causes priority inversion or missed interrupts.
- :material-check-circle: **Use When** — Any I/O where the CPU must react to an external event (byte received, DMA complete, timer overflow) with bounded latency.
</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    In interrupt-driven I/O the CPU configures a peripheral and then returns to doing other work. When the peripheral completes an operation (byte received, conversion done, timer expired), it asserts an interrupt line. The CPU's hardware interrupt controller suspends the current execution context, saves state, and executes the ISR. The ISR does the minimum necessary work — reads the data register, clears the interrupt flag, and posts a notification — then returns and the interrupted context resumes.

!!! success "Embedded Context"
    Almost all firmware I/O is interrupt-driven in production: UART RX ISR copies received bytes to a ring buffer; ADC end-of-conversion ISR stores the sample and starts the next conversion; CAN RX ISR reads the mailbox into a message struct and posts to an event queue; DMA transfer-complete ISR swaps double buffers and starts the next DMA. The alternative — polling — wastes CPU cycles checking status registers that are usually not yet set.

## :material-vector-polyline: Structure

```mermaid
flowchart TD
    A[Hardware Event: byte received, DMA done, timer tick] --> B[NVIC asserts interrupt]
    B --> C[CPU saves context, jumps to ISR]
    C --> D[ISR: read data register]
    D --> E[ISR: clear interrupt flag]
    E --> F{Post to queue / set flag}
    F -->|xQueueSendFromISR| G[Event Queue]
    F -->|vTaskNotifyFromISR| H[Task Notification]
    G --> I[Handler Task dequeues and processes]
    H --> I
    C --> J[ISR: portYIELD_FROM_ISR if higher-priority task unblocked]
    J --> I
```

## :material-book-open-variant: Pattern Analysis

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

## :material-code-tags: Implementation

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

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **Too much work in the ISR**: parsing protocol frames, logging, or updating complex data structures in an ISR extends its execution time, blocks lower-priority interrupts, and inflates interrupt latency for all other sources. ISRs should do the absolute minimum: read data, clear flags, post to a queue or set a flag.
    - **Not clearing the interrupt flag**: if the peripheral interrupt flag is not cleared before the ISR returns, the NVIC immediately re-asserts the interrupt, causing an infinite loop of ISR re-entry that starves all tasks.
    - **Using non-ISR-safe API inside an ISR**: calling `xQueueSend` (blocking) instead of `xQueueSendFromISR` (non-blocking, ISR-safe) inside an ISR causes the scheduler to be called with interrupts disabled, leading to a hard fault or assertion failure in the RTOS.

!!! danger "Safety Risk"
    In a safety-critical power converter, a high-priority overcurrent interrupt must execute within 1 µs to shut down the inverter before permanent damage. If a lower-priority UART TX ISR is running with the same or higher NVIC priority and blocks the overcurrent ISR, the inverter may be destroyed. Always assign interrupt priorities with care: safety-critical protection ISRs must have the highest NVIC priority (lowest priority number on ARM Cortex-M).

## :material-flask: Test Plan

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

## :material-help-circle: Flashcards

???+ question "What is the Interrupt-Driven pattern and why is it important in embedded systems?"
    Interrupt-driven I/O allows the CPU to perform useful work while peripherals operate independently. When a peripheral event occurs, hardware asserts an interrupt, the CPU executes a short ISR to service it, and resumes. This eliminates polling loops that waste CPU cycles checking status registers, reduces average interrupt latency compared to polling, and allows multiple peripherals to share the CPU without explicit scheduling.

???+ question "What are the real-time / memory constraints addressed by Interrupt-Driven?"
    Real-time: interrupt latency is bounded by the sum of: current instruction completion time + highest-priority ISR execution time + context save time. Memory: ISR stack is separate from task stacks on ARM Cortex-M; each ISR shares the MSP (Main Stack Pointer) stack — its size must accommodate the deepest nested ISR call depth. The ISR itself must have minimal local variable usage to keep stack pressure low.

???+ question "How is Interrupt-Driven implemented in an RTOS environment?"
    Configure the peripheral interrupt in the NVIC with `NVIC_SetPriority` and `NVIC_EnableIRQ`. The ISR function is defined with the vendor-specific name (e.g., `USART1_IRQHandler` on STM32) or registered via `irq_connect` on Zephyr. Inside the ISR, use only ISR-safe RTOS APIs (`xQueueSendFromISR`, `vTaskNotifyGiveFromISR`) and always call `portYIELD_FROM_ISR` at the end if a higher-priority task was unblocked.

???+ question "What safety considerations apply to Interrupt-Driven?"
    (1) NVIC priority assignment: safety-critical ISRs must have higher priority (lower priority number) than non-critical ISRs. (2) On FreeRTOS, ISRs that call RTOS API must have priority at or below `configMAX_SYSCALL_INTERRUPT_PRIORITY`; higher-priority ISRs must not call any RTOS API. (3) Spurious interrupts (hardware noise, glitches) must be counted and reported to the fault manager. (4) All shared data between ISR and task must be declared `volatile` or accessed through `std::atomic`.

## :material-clipboard-check: Self Test

=== "Question 1"
    Your FreeRTOS application uses UART, SPI, and a systick timer interrupt. The UART ISR posts to a queue using `xQueueSendFromISR`. What NVIC priority range must the UART ISR use, and what happens if you violate this rule?

=== "Answer 1"
    The UART ISR priority must be numerically at or above (lower urgency than) `configMAX_SYSCALL_INTERRUPT_PRIORITY` (e.g., priority 5 or higher on a system where 0 is highest). If the UART ISR priority is set to 0–4 (higher urgency), calling `xQueueSendFromISR` from that ISR triggers an assertion or hard fault because the RTOS critical section mechanism uses `BASEPRI` to mask interrupts at or below `configMAX_SYSCALL_INTERRUPT_PRIORITY` — a higher-priority ISR bypasses this mask and calls the non-reentrant RTOS API unsafely.

=== "Question 2"
    An engineer observes that the UART ISR fires correctly but after about 30 minutes the system stops receiving data. The ISR fault counter is zero. What is the most likely cause?

=== "Answer 2"
    The UART overrun error (ORE) flag has been set, which on most STM32 UARTs locks the receive data register and stops generating RX-not-empty (RXNE) interrupts. Fix: in the UART ISR, check and clear the ORE flag (and other error flags: FE, NE, PE) before reading the data register. Configure `USART_CR3.OVRDIS = 0` (overrun detection enabled) and add an error counter that increments when ORE is cleared. Investigate the root cause of the overrun — either the ISR is too slow or the baud rate requires a DMA-based approach.

## :material-check-circle: Summary

- Interrupt-driven I/O frees the CPU from polling loops, enabling productive work between peripheral events.
- ISRs must be kept short: read data, clear flags, post notification — nothing more.
- NVIC priorities must be planned carefully; safety-critical ISRs need the highest priority.
- **Embedded tip:** On STM32 Cortex-M4, use the DWT cycle counter (`DWT->CYCCNT`) to measure ISR execution time in cycles during development. Profile every ISR and set a maximum cycle budget (e.g., 200 cycles = 100 ns at 200 MHz); alert if any ISR exceeds it during testing.
