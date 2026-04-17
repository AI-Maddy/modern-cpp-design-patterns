# :material-timer-sand: ISR Deferred Work Pattern

<div class="grid cards" markdown>
- :material-lightbulb-on: **Intuition** — The ISR does the bare minimum (read register, clear flag, post token), then a task does all the heavy lifting with full OS access.
- :material-vector-polyline: **Structure** — ISR runs fast (minimal work) → posts to deferred queue → task/thread processes the deferred item.
- :material-alert: **Pitfall** — If the deferred queue fills up because the handler task is preempted, the ISR has nowhere to post — always monitor queue depth.
- :material-check-circle: **Use When** — ISR processing involves memory allocation, protocol parsing, logging, or any OS-blocking call that is not ISR-safe.
</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    ISR Deferred Work splits interrupt processing into two halves: the top half (ISR) does only what must happen with hardware timing — reading a data register, acknowledging the interrupt, recording a timestamp — and immediately posts a work item to a queue. The bottom half (a dedicated task) dequeues and processes the work item with full access to OS services, large stack, blocking calls, and complex algorithms.

!!! success "Embedded Context"
    Linux kernel's `softirq` and `tasklet` mechanisms are textbook examples of this pattern. In embedded RTOS firmware: the DMA half-transfer ISR posts the buffer pointer to a DSP task queue; the CAN RX ISR saves the raw frame and posts a notification to the protocol parser task; the ADC end-of-sequence ISR posts a sample pointer to the signal processing task. The pattern is essential wherever the processing that needs to happen in response to an interrupt exceeds 5–10 µs.

## :material-vector-polyline: Structure

```mermaid
flowchart TD
    A[Hardware Interrupt fires] --> B[ISR: read hardware register]
    B --> C[ISR: clear interrupt flag]
    C --> D[ISR: copy minimal data to work item]
    D --> E[ISR: post work item to deferred queue]
    E --> F[ISR: return - fast exit]
    F --> G{Scheduler: higher priority task unblocked?}
    G -->|Yes| H[Context switch to Handler Task]
    G -->|No| I[Continue interrupted context]
    H --> J[Handler Task: dequeue work item]
    J --> K[Handler Task: full processing - OS APIs OK, long execution OK]
    K --> J
```

## :material-book-open-variant: Pattern Analysis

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

## :material-code-tags: Implementation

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

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **Accessing OS services in the top half**: calling `xSemaphoreGive` (non-ISR variant) instead of `xSemaphoreGiveFromISR` in the ISR corrupts RTOS internal state. Every OS call inside an ISR must use its `FromISR` variant.
    - **Copying too much data in the ISR**: if the ISR copies a 1 KB frame into the work item before posting, the ISR execution time may exceed its budget. Instead, post only a pointer to the pre-allocated buffer — use a memory pool to provide ISR-safe buffer allocation.
    - **Handler task priority too low**: if the deferred handler task has a low priority, it may wait for many milliseconds before running, allowing the deferred queue to fill up under burst load. The handler task should have a higher priority than background tasks.

!!! danger "Safety Risk"
    In a safety-critical motor drive, the overcurrent fault ISR must quickly disable the PWM outputs. If this ISR defers the fault action to a task that may be delayed by a higher-priority telemetry task, the motor may be permanently damaged before the fault action executes. Safety-critical shutdown actions must happen directly in the ISR top half — only non-critical logging and reporting should be deferred.

## :material-flask: Test Plan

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

## :material-help-circle: Flashcards

???+ question "What is ISR Deferred Work and why is it important in embedded systems?"
    ISR Deferred Work splits interrupt processing into a fast top half (ISR — minimal hardware interaction) and a slower bottom half (task — full processing). This is critical because ISRs have strict constraints: no blocking, no complex algorithms, no OS calls requiring a scheduler. By deferring work to a task, the system gets the low-latency hardware responsiveness of interrupts combined with the full capability of task context.

???+ question "What are the real-time / memory constraints addressed by ISR Deferred Work?"
    ISR top half must complete in a bounded, short time (target <5 µs for most embedded systems). Memory: work items posted from the ISR must be fixed-size and from a static pool — no dynamic allocation. The deferred queue must be sized to absorb the maximum number of outstanding work items between two consecutive handler task activations.

???+ question "How is ISR Deferred Work implemented in an RTOS environment?"
    Top half: configure peripheral, in ISR read data into a static work struct from a pool, call `xQueueSendFromISR` to post the struct, call `portYIELD_FROM_ISR`. Bottom half: the handler task calls `xQueueReceive` in a loop, processes each work struct, and returns the struct to the pool via `xQueueSend` on the free list. FreeRTOS `xTimerPendFunctionCallFromISR` is an alternative that posts a function pointer to the timer daemon task for deferred execution.

???+ question "What safety considerations apply to ISR Deferred Work?"
    Safety-critical immediate actions (PWM disable, relay open) must remain in the ISR top half. Only reporting, logging, and non-critical state updates should be deferred. The deferred handler task must be supervised by the watchdog to detect if it stops processing. Queue overflow must be detected and reported — a full deferred queue means the system is overloaded and may miss events.

## :material-clipboard-check: Self Test

=== "Question 1"
    A SPI DMA completion ISR needs to: (1) copy 256 bytes from DMA buffer to application buffer, (2) compute a CRC32 checksum, (3) log the result to a UART. Which operations belong in the ISR top half and which in the bottom half?

=== "Answer 1"
    Top half (ISR): post the DMA buffer pointer (not a copy) and transfer length to the deferred queue. That is all — no copy, no CRC, no logging. Bottom half (task): dequeue the pointer, copy 256 bytes to the application buffer (if a copy is needed), compute CRC32, compare to expected, log the result. The ISR executes in ~10 cycles; the task may take 50–200 µs — that is fine because it runs in task context where preemption is allowed.

=== "Question 2"
    The deferred work queue has capacity 8. Under peak load, the SPI DMA fires 10 times per second and the handler task runs at 50 Hz (every 20 ms). Is the queue sufficient?

=== "Answer 2"
    In 20 ms at 10 Hz = 0.2 events per 20 ms interval on average. Peak burst: if all 10 events arrive in a 20 ms window (impossible at 10 Hz), that is 10 items — exceeding the queue of 8. At 10 Hz the maximum burst in one 20 ms handler period is 10/50 = 0.2 events, well within queue capacity. However, if the handler task is preempted for 200 ms (e.g., by a higher-priority task running a long computation), up to 2 events accumulate — still fine. Size the queue for the maximum preemption window divided by the minimum inter-event interval: 200 ms / 100 ms = 2 events minimum, but use 8 for margin.

## :material-check-circle: Summary

- ISR Deferred Work keeps ISRs fast by doing only hardware interaction in the top half and deferring all processing to a task.
- Work items must be fixed-size structs from a static pool; never allocate memory in an ISR.
- The handler task priority must be high enough to drain the queue before it overflows under worst-case burst load.
- **Embedded tip:** Always measure ISR top half execution time with the DWT cycle counter and assert it stays below a budget (e.g., 500 cycles). If it grows over releases as developers add "just a small thing" to the ISR, the budget assertion catches the regression during CI.
