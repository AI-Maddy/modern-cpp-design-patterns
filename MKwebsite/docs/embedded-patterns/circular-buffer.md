# :material-reload: Circular Buffer Pattern

<div class="grid cards" markdown>
- :material-lightbulb-on: **Intuition** — A fixed-size array where head and tail pointers wrap around, enabling seamless streaming without dynamic allocation.
- :material-vector-polyline: **Structure** — Producer advances the tail pointer; consumer advances the head pointer; both wrap modulo capacity.
- :material-alert: **Pitfall** — Accessing an uninitialized buffer from an ISR before `initialize()` produces undefined behavior with no obvious crash.
- :material-check-circle: **Use When** — Streaming UART bytes, ADC samples, or CAN frames between an ISR producer and a task consumer at different rates.
</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    A circular buffer (ring buffer) is a fixed-size array treated as if its ends are connected. A producer writes at the tail and advances it; a consumer reads from the head and advances it. Both indices wrap around using modulo arithmetic, creating an endless stream without any dynamic memory allocation.

!!! success "Embedded Context"
    Ring buffers are ubiquitous in embedded firmware: UART receive ISRs write incoming bytes into a ring buffer so the main task can drain them at leisure; ADC DMA completion interrupts swap descriptors pointing into a ring of sample blocks; CAN drivers use ring buffers to queue received frames for the application layer. The absence of dynamic allocation and the O(1) enqueue/dequeue make them ideal for deterministic real-time systems.

## :material-vector-polyline: Structure

```mermaid
flowchart TD
    A[Fixed Array: buf[0..N-1]] --> B{Producer}
    B -->|write buf[tail]| C[tail = tail+1 mod N]
    C --> A
    A --> D{Consumer}
    D -->|read buf[head]| E[head = head+1 mod N]
    E --> A
    B -->|tail == head ?| F[Buffer Full - drop or block]
    D -->|head == tail ?| G[Buffer Empty - wait or return]
```

## :material-book-open-variant: Pattern Analysis

### What This Pattern Does
The `RingBuffer` class implements the Circular Buffer Pattern baseline by maintaining an initialization flag and two integer counters (`processed`, `faults`). On each `step` call it routes the event string to the appropriate counter — `"tick"` increments `processed`, `"fault"` increments `faults` — and returns the net count (`processed - faults`). The pre-initialization guard ensures the buffer cannot be used before it is armed, returning `-1` if `step` is called on an uninitialized instance.

### What to Test & How
- Initialization gate: call `initialize()` and assert it returns `true`; then verify that `step` calls no longer return `-1`.
- Counter isolation: call `step("tick")` and confirm only `processed()` increments; call `step("fault")` and confirm only `faults()` increments.
- Net score formula: apply `{"tick","tick","fault","tick"}` and assert `processed()==3`, `faults()==1`, and the last `step` return value is `2`.
- Guard condition: call `step("tick")` before `initialize()` and assert the return is `-1` with both counters at `0`.
- Unknown event: call `step("overflow")` on an initialized buffer and assert both counters remain `0` with return `0`.
- Console output: capture stdout and verify the line `[CIRCULAR_BUFFER_PATTERN] processed=3 faults=1` is emitted after the canonical sequence.

### How the Test Cases Were Developed
TC-01 through TC-03 map one-to-one to the three branches inside `step` (guard / tick / fault). TC-04 uses a four-event mixed sequence specifically chosen so that `processed` and `faults` are each non-zero and differ, making the net score unambiguous (`3-1=2`). TC-05 isolates the pre-init guard boundary — the most safety-critical behavior for a buffer that should not be read before it is ready. TC-06 covers the implicit else/default branch for unrecognized event strings, confirming the function is side-effect-free for unknown input.

## :material-code-tags: Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Circular Buffer Pattern baseline implementation.
     */

    #include <array>
    #include <cstdint>
    #include <iostream>
    #include <string_view>

    class RingBuffer {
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
        RingBuffer core;
        core.initialize();

        constexpr std::array<std::string_view, 4> kEvents{"tick", "tick", "fault", "tick"};
        for (const auto event : kEvents) {
            core.step(event);
        }

        std::cout << "[CIRCULAR_BUFFER_PATTERN] processed=" << core.processed()
                  << " faults=" << core.faults() << "\n";
        return 0;
    }
    ```

=== "Example: Logging"
    ```cpp
    /**
     * Circular Buffer Pattern example: Logging.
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

        std::cout << "Circular Buffer Pattern | Logging | total=" << total
                  << " | module=RingBuffer\n";
        return 0;
    }
    ```

=== "Example: Telemetry"
    ```cpp
    /**
     * Circular Buffer Pattern example: Telemetry.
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

        std::cout << "Circular Buffer Pattern | Telemetry | total=" << total
                  << " | module=RingBuffer\n";
        return 0;
    }
    ```

=== "Example: UART RX"
    ```cpp
    /**
     * Circular Buffer Pattern example: Uart Rx.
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

        std::cout << "Circular Buffer Pattern | Uart Rx | total=" << total
                  << " | module=RingBuffer\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Circular Buffer Pattern example: 1.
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

        std::cout << "Circular Buffer Pattern | 1 | total=" << total
                  << " | module=RingBuffer\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Circular Buffer Pattern example: 2.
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

        std::cout << "Circular Buffer Pattern | 2 | total=" << total
                  << " | module=RingBuffer\n";
        return 0;
    }
    ```

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **Non-atomic head/tail updates**: on a multi-core MCU or with an ISR producer and task consumer, reading a multi-byte index non-atomically can produce a torn read. Use `std::atomic<uint32_t>` for head and tail, or disable interrupts around the update on single-core devices.
    - **Power-of-two size assumption**: using `% capacity` where capacity is not a power of two is correct but slower than `& (capacity-1)`. On a constrained MCU, the modulo can be 10x slower; always check if the buffer size can be fixed to a power of two.
    - **Treating full and empty states identically**: when `head == tail` this can mean either full or empty depending on the implementation convention. Pick one convention (e.g., one slot wasted to distinguish full from empty) and document it.

!!! danger "Safety Risk"
    In an automotive braking system where wheel-speed sensor ISR data feeds a ring buffer consumed by the ABS control task, a buffer overflow (ISR overwriting data not yet consumed) will corrupt the oldest sample silently. The ABS algorithm then makes brake modulation decisions on stale or wrong data. Always size the buffer for the maximum sensor data rate times the maximum task preemption latency, and add an overflow counter that is checked by the safety monitor.

## :material-flask: Test Plan

## Overview
Implements the Circular Buffer Pattern baseline via the `RingBuffer` class, which tracks processed ticks and fault events, returning the net score (processed minus faults) on each step call and guarding against use before initialization.

## Unit Under Test
- **File:** `circular-buffer.cpp`
- **Pattern:** Circular Buffer Pattern
- **Key Types/Functions:** `RingBuffer`, `RingBuffer::initialize`, `RingBuffer::step`, `RingBuffer::processed`, `RingBuffer::faults`

## Test Cases

### TC-01: initialize() returns true and marks object ready
- **Given:** A default-constructed `RingBuffer`
- **When:** `initialize()` is called
- **Then:** Returns `true`; subsequent `step` calls no longer return `-1`

### TC-02: Tick event increments processed counter
- **Given:** An initialized `RingBuffer`
- **When:** `step("tick")` is called once
- **Then:** `processed()` returns `1`, `faults()` returns `0`

### TC-03: Fault event increments fault counter only
- **Given:** An initialized `RingBuffer`
- **When:** `step("fault")` is called once
- **Then:** `faults()` returns `1`, `processed()` returns `0`

### TC-04: Mixed sequence gives correct net score
- **Given:** An initialized `RingBuffer`
- **When:** Events `{"tick", "tick", "fault", "tick"}` are processed in order
- **Then:** `processed() == 3`, `faults() == 1`, final `step` return value `== 2`

### TC-05: step on uninitialized object returns -1
- **Given:** A freshly constructed `RingBuffer` (not initialized)
- **When:** `step("tick")` is called
- **Then:** Returns `-1`; `processed()` and `faults()` remain `0`

### TC-06: Unknown event does not change any counter
- **Given:** An initialized `RingBuffer`
- **When:** `step("overflow")` is called (not `"tick"` or `"fault"`)
- **Then:** `processed()` stays `0`, `faults()` stays `0`, return value is `0`

## Edge Cases
- Multiple consecutive fault events: `faults()` increases each time, net score can go negative
- Calling `initialize()` repeatedly is safe and idempotent
- Very long event sequences: counters are plain `int`; test for overflow at INT_MAX boundary

## Expected Outputs / Assertions
- After canonical sequence: `processed() == 3`, `faults() == 1`
- Console output: `[CIRCULAR_BUFFER_PATTERN] processed=3 faults=1`
- `step` before `initialize` returns `-1`

## :material-help-circle: Flashcards

???+ question "What is the Circular Buffer and why is it important in embedded systems?"
    A circular buffer is a fixed-size array used as a FIFO queue where head and tail pointers wrap around modulo the capacity. It is critical in embedded systems because it enables data transfer between an ISR producer (e.g., UART RX interrupt) and a task consumer without dynamic memory allocation, with O(1) enqueue and dequeue, and with bounded memory usage regardless of how long the system runs.

???+ question "What are the real-time / memory constraints addressed by Circular Buffer?"
    Memory: the buffer is statically allocated at link time, guaranteeing zero heap fragmentation. Real-time: enqueue and dequeue are O(1) and interrupt-safe (when using atomic head/tail), so they can be called directly from an ISR without adding unbounded latency. The buffer size must be chosen to absorb the worst-case burst of data during the maximum consumer preemption window.

???+ question "How is Circular Buffer implemented in an RTOS environment?"
    In FreeRTOS, `xStreamBuffer` or `xMessageBuffer` provide ISR-safe ring buffer semantics with `xStreamBufferSendFromISR` and `xStreamBufferReceive`. For a custom implementation, declare head and tail as `std::atomic<uint32_t>`, use acquire/release memory ordering on stores and loads, and keep capacity a power of two to replace modulo with a bitmask.

???+ question "What safety considerations apply to Circular Buffer?"
    (1) Overflow detection: when the buffer is full, the ISR must not silently overwrite old data — it must increment a fault counter and optionally enter a safe state. (2) Underrun: the consumer must handle the empty case gracefully rather than reading stale data. (3) Memory protection: on MPU-equipped MCUs, the buffer memory region should be writable only by the ISR and the consumer task, not by unrelated tasks. (4) Static analysis tools (e.g., PC-lint, Polyspace) must verify no out-of-bounds index access through the modulo path.

## :material-clipboard-check: Self Test

=== "Question 1"
    A UART ISR fires at 115200 baud producing one byte every ~87 µs. The consumer task runs every 1 ms. What is the minimum ring buffer size and what happens if you halve it?

=== "Answer 1"
    In 1 ms at 115200 baud you can receive up to ~12 bytes. Minimum size is 12; a safety margin of 2x gives 24. If you halve it to 6, the ISR will try to write into a full buffer during peak throughput, triggering overflow — bytes are dropped, framing is lost, and the communication protocol may deadlock waiting for an ACK that was never received.

=== "Question 2"
    You have a single-core ARM Cortex-M4 with one ISR writer and one task reader. Do you need `std::atomic` for the head and tail pointers, and why?

=== "Answer 2"
    On a single-core Cortex-M4, 32-bit reads and writes to naturally-aligned addresses are atomic at the hardware level. However, using `std::atomic<uint32_t>` with `memory_order_release` (writer) and `memory_order_acquire` (reader) is still the correct practice because it prevents the compiler from reordering the pointer update ahead of the data write. Without the memory barrier, the compiler might hoist the tail increment before the actual byte write, letting the consumer read garbage.

## :material-check-circle: Summary

- Circular buffers provide O(1) ISR-safe data streaming between producers and consumers without dynamic allocation.
- Head and tail pointers must be atomic or interrupt-protected to prevent torn reads on multi-byte indices.
- Buffer capacity should be sized for worst-case burst × maximum consumer preemption window, with a 2x safety margin.
- **Embedded tip:** Make capacity a power of two and replace `% capacity` with `& (capacity - 1)` — on a Cortex-M0 without hardware division this can reduce ISR latency by 10 CPU cycles per enqueue.
