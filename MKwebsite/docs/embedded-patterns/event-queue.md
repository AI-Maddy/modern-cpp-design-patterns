# :material-inbox: Event Queue Pattern

<div class="grid cards" markdown>
- :material-lightbulb-on: **Intuition** — ISRs post events to a queue and return immediately; a task drains the queue at its own pace with full OS services available.
- :material-vector-polyline: **Structure** — ISR enqueues event → EventQueue → task dequeues → Handler processes with full stack and blocking calls allowed.
- :material-alert: **Pitfall** — Posting a complex heap-allocated event struct from an ISR risks malloc inside interrupt context — always use fixed-size, statically-pooled event objects.
- :material-check-circle: **Use When** — Multiplexing multiple interrupt sources (UART, CAN, GPIO, timers) onto a single application processing task.
</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    The Event Queue pattern decouples interrupt service routines from event processing logic by having ISRs post minimal event descriptors to a thread-safe queue and return immediately. A dedicated task blocks on the queue, dequeues events one by one, and processes them with full access to OS services, large stack, and blocking calls — none of which are safe inside an ISR.

!!! success "Embedded Context"
    In automotive body control modules (BCM), dozens of GPIO interrupts (door switches, window switches, park sensors) post events to a single BCM event queue processed by one application task. In industrial motor drives, encoder overflow, fault pin, and communication timeout events all flow through an event queue to a centralized fault handler. FreeRTOS event groups and message buffers are the canonical RTOS-native implementation of this pattern.

## :material-vector-polyline: Structure

```mermaid
sequenceDiagram
    participant HW as Hardware / Peripheral
    participant ISR
    participant EventQueue
    participant Handler as Handler Task

    HW->>ISR: hardware interrupt fires
    ISR->>EventQueue: xQueueSendFromISR(event)
    ISR-->>HW: clear flag, return fast
    loop Handler task
        Handler->>EventQueue: xQueueReceive(block)
        EventQueue-->>Handler: event
        Handler->>Handler: process event (OS services OK)
    end
```

## :material-book-open-variant: Pattern Analysis

### What This Pattern Does
The `EventQueue` class implements the Event Queue Pattern baseline, maintaining an initialization flag and two counters. Each `step` call represents posting and draining one event: `"tick"` models a successfully enqueued and dispatched event (incrementing `processed`), `"fault"` models an event that caused a processing error or queue overflow (incrementing `faults`). The net return value reflects queue health. The pre-initialization guard (`step` returns `-1`) models the requirement that the queue must be allocated before any event can be posted.

### What to Test & How
- Initialization: call `initialize()` and verify it returns `true`.
- Enqueue/dispatch path: `step("tick")` increments only `processed()`.
- Fault path: `step("fault")` increments only `faults()`.
- Accumulation: apply `{"tick","tick","fault","tick"}` and assert `processed()==3`, `faults()==1`, return `==2`.
- Pre-init guard: `step("tick")` before `initialize()` returns `-1` with counters at `0`.
- Unknown event: `step("timeout")` leaves both counters at `0` and returns `0`.
- Console output: verify `[EVENT_QUEUE_PATTERN] processed=3 faults=1`.

### How the Test Cases Were Developed
TC-01 through TC-03 cover each of the three code branches in `step`. TC-04 applies a mixed four-event sequence to verify independent counter accumulation — the chosen sequence (`3 ticks, 1 fault`) produces a net of `2`, which is easy to verify independently. The unknown event `"timeout"` in TC-06 was chosen because timeouts are a real event-queue concept; confirming it is silently dropped ensures the queue does not process unregistered event types. TC-05 probes the guard boundary at the most safety-critical point.

## :material-code-tags: Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Event Queue Pattern baseline implementation.
     */

    #include <array>
    #include <cstdint>
    #include <iostream>
    #include <string_view>

    class EventQueue {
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
        EventQueue core;
        core.initialize();

        constexpr std::array<std::string_view, 4> kEvents{"tick", "tick", "fault", "tick"};
        for (const auto event : kEvents) {
            core.step(event);
        }

        std::cout << "[EVENT_QUEUE_PATTERN] processed=" << core.processed()
                  << " faults=" << core.faults() << "\n";
        return 0;
    }
    ```

=== "Example: Interrupt Events"
    ```cpp
    /**
     * Event Queue Pattern example: Interrupt Events.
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

        std::cout << "Event Queue Pattern | Interrupt Events | total=" << total
                  << " | module=EventQueue\n";
        return 0;
    }
    ```

=== "Example: RTOS Events"
    ```cpp
    /**
     * Event Queue Pattern example: Rtos Events.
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

        std::cout << "Event Queue Pattern | Rtos Events | total=" << total
                  << " | module=EventQueue\n";
        return 0;
    }
    ```

=== "Example: State Machine"
    ```cpp
    /**
     * Event Queue Pattern example: State Machine.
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

        std::cout << "Event Queue Pattern | State Machine | total=" << total
                  << " | module=EventQueue\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Event Queue Pattern example: 1.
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

        std::cout << "Event Queue Pattern | 1 | total=" << total
                  << " | module=EventQueue\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Event Queue Pattern example: 2.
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

        std::cout << "Event Queue Pattern | 2 | total=" << total
                  << " | module=EventQueue\n";
        return 0;
    }
    ```

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **Dynamic allocation of event structs in ISR**: calling `new` or `malloc` inside an ISR to allocate an event struct is undefined behavior on most RTOSes (heap is not ISR-safe). Use a fixed-size static memory pool or embed the event data directly in the queue entry.
    - **Queue too small for burst events**: if 10 GPIO interrupts can fire in rapid succession but the queue holds only 4 events, the 5th ISR call to `xQueueSendFromISR` returns `pdFALSE` and the event is silently lost. Always check the return value and increment a fault counter on overflow.
    - **Forgetting `portYIELD_FROM_ISR`**: after calling `xQueueSendFromISR` with `xHigherPriorityTaskWoken = pdTRUE`, you must call `portYIELD_FROM_ISR` at the end of the ISR to yield to the unblocked handler task immediately.

!!! danger "Safety Risk"
    In a safety-critical airbag controller (ISO 26262 ASIL-D), if the event queue for firing commands overflows because the handler task is delayed by a lower-priority task holding a shared mutex, the firing command is dropped. The airbag does not deploy. Always assign the airbag event handler the highest RTOS priority, give it a dedicated queue, and verify queue depth under worst-case scheduler preemption with system-level timing analysis.

## :material-flask: Test Plan

## Overview
Implements the Event Queue Pattern baseline via the `EventQueue` class, which counts queued ticks and fault events and guards against use before initialization, returning the net count on each step.

## Unit Under Test
- **File:** `event-queue.cpp`
- **Pattern:** Event Queue Pattern
- **Key Types/Functions:** `EventQueue`, `EventQueue::initialize`, `EventQueue::step`, `EventQueue::processed`, `EventQueue::faults`

## Test Cases

### TC-01: initialize() returns true
- **Given:** Default-constructed `EventQueue`
- **When:** `initialize()` called
- **Then:** Returns `true`

### TC-02: Tick event is enqueued/processed
- **Given:** Initialized `EventQueue`
- **When:** `step("tick")` called once
- **Then:** `processed() == 1`, `faults() == 0`

### TC-03: Fault event increments fault counter
- **Given:** Initialized `EventQueue`
- **When:** `step("fault")` called once
- **Then:** `faults() == 1`, `processed() == 0`

### TC-04: Mixed sequence yields correct state
- **Given:** Initialized `EventQueue`
- **When:** `{"tick", "tick", "fault", "tick"}` processed
- **Then:** `processed() == 3`, `faults() == 1`, return `== 2`

### TC-05: step before initialize returns -1
- **Given:** Uninitialized `EventQueue`
- **When:** `step("tick")` called
- **Then:** Returns `-1`; both counters at `0`

### TC-06: Unrecognized event type is dropped
- **Given:** Initialized `EventQueue`
- **When:** `step("timeout")` called
- **Then:** Both counters remain `0`, returns `0`

## Edge Cases
- Event queues typically have a finite capacity; the baseline does not model overflow—verify behavior when fault count exceeds processed count
- Thread-safety is not modeled in the baseline; concurrent `step` calls require external synchronization
- `initialize()` idempotency: repeated calls must not reset counters

## Expected Outputs / Assertions
- After canonical sequence: `processed() == 3`, `faults() == 1`
- Console output: `[EVENT_QUEUE_PATTERN] processed=3 faults=1`
- Uninitialized `step` returns `-1`

## :material-help-circle: Flashcards

???+ question "What is the Event Queue pattern and why is it important in embedded systems?"
    The Event Queue pattern decouples ISR producers from task consumers by having ISRs post minimal event descriptors to a thread-safe queue and return immediately. This is critical because ISRs have strict constraints: no blocking, no heap allocation, no long execution. By offloading processing to a task, the pattern allows complex event handling (state machine transitions, protocol parsing, logging) while keeping ISR latency minimal and bounded.

???+ question "What are the real-time / memory constraints addressed by Event Queue?"
    Memory: event structs must be fixed-size and statically allocated (from a pool or embedded in the queue) — no dynamic allocation in ISR context. Real-time: the ISR side is O(1) and non-blocking (just a queue write with interrupt context safety). The handler task's WCET per event must be bounded and analyzed; if it can be preempted, the queue must absorb events during preemption windows.

???+ question "How is Event Queue implemented in an RTOS environment?"
    On FreeRTOS: create a `QueueHandle_t` with `xQueueCreate` (or `xQueueCreateStatic` for deterministic allocation). ISRs call `xQueueSendFromISR` with a `BaseType_t xHigherPriorityTaskWoken` variable and call `portYIELD_FROM_ISR` at the end. The handler task calls `xQueueReceive` with a timeout equal to the watchdog kick interval to ensure liveness even when the queue is idle.

???+ question "What safety considerations apply to Event Queue?"
    (1) Queue overflow must be detected and reported — check the `xQueueSendFromISR` return value and increment a fault counter. (2) Event priority: if some events are more urgent (safety-critical fault) than others (telemetry), use separate queues with different handler task priorities or a priority queue. (3) Event ordering: a FIFO queue preserves temporal ordering of events from a single source but not across multiple ISR sources; document and test the assumed ordering. (4) Verify the queue never overflows during worst-case load in system integration testing.

## :material-clipboard-check: Self Test

=== "Question 1"
    Three ISRs — UART RX (fires up to 100 times/s), CAN RX (fires up to 500 times/s), and a GPIO edge (fires up to 10 times/s) — all post to the same event queue. The handler task runs at 1 kHz (1 ms period). What minimum queue depth is needed?

=== "Answer 1"
    In the worst case all three ISRs fire during one 1 ms handler period: UART 0.1 events/ms, CAN 0.5 events/ms, GPIO 0.01 events/ms = ~0.61 events/ms on average, but with burst allowance (CAN can burst 8 frames per message). Dimension for 10–20 entries with a 2x safety margin giving 20–40. Log queue high-water mark during system testing and validate that the queue never fills beyond 50% under worst-case load.

=== "Question 2"
    Your event queue handler processes a `CAN_FAULT` event by calling `HAL_CAN_Stop()`, which blocks for up to 5 ms waiting for the CAN bus to go idle. Meanwhile new events accumulate in the queue. What problem does this cause and how do you fix it?

=== "Answer 2"
    The 5 ms blocking call in the handler starves the queue for 5 ms. If the queue is small (e.g., 4 entries) and high-frequency events continue arriving during this window, the queue overflows and events are lost. Fix: split fault handling into two phases — post a `CAN_STOP_COMMAND` event to a separate low-priority fault handler task that does the blocking `HAL_CAN_Stop()`, while the main event queue handler continues draining other events. Never block for long periods inside a shared event handler.

## :material-check-circle: Summary

- Event Queue decouples ISR producers (fast, constrained context) from task consumers (full OS services available).
- Event structs must be fixed-size and statically allocated; never use `new`/`malloc` in ISR context.
- Always check `xQueueSendFromISR` return value and call `portYIELD_FROM_ISR` when the task is unblocked.
- **Embedded tip:** Monitor queue high-water mark (`uxQueueMessagesWaiting`) in the handler task and expose it as a system health metric — a queue that is consistently half-full is a warning that the handler is too slow for the event rate and a burst will eventually cause overflow.
