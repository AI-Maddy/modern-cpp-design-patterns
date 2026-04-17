# :material-robot: Active Object Pattern

<div class="grid cards" markdown>
- :material-lightbulb-on: **Intuition** — Give each object its own private thread and message queue so callers never block waiting for it.
- :material-vector-polyline: **Structure** — Client enqueues a MethodRequest; Scheduler dequeues and dispatches to Servant in the object's own thread.
- :material-alert: **Pitfall** — Queue overflow under burst load silently drops requests if the queue is bounded without back-pressure.
- :material-check-circle: **Use When** — A peripheral driver or sensor object must perform blocking operations without stalling the caller task.
</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    The Active Object pattern decouples when a method is called from when it executes by placing method invocations on an internal queue and processing them in a dedicated private thread. The caller returns immediately; the object's thread does the real work asynchronously.

!!! success "Embedded Context"
    Used in automotive ECUs for CAN message processing (each ECU node runs as an active object with its own mailbox), in RTOS-based telemetry systems where sensor fusion tasks must not block the high-priority control loop, and in motor controller firmware where torque commands are queued to a servo driver object that executes in a lower-priority real-time thread.

## :material-vector-polyline: Structure

```mermaid
sequenceDiagram
    participant Client
    participant MethodRequestQueue
    participant Scheduler
    participant Servant

    Client->>MethodRequestQueue: enqueue(MethodRequest)
    Client-->>Client: returns immediately
    loop Scheduler thread
        Scheduler->>MethodRequestQueue: dequeue()
        MethodRequestQueue-->>Scheduler: MethodRequest
        Scheduler->>Servant: execute(request)
        Servant-->>Scheduler: result/future
    end
```

## :material-book-open-variant: Pattern Analysis

### What This Pattern Does
The `ActiveObject` class implements the Active Object Pattern baseline by maintaining an internal initialization guard and two integer counters (`processed` and `faults`). On each `step` call it inspects the event string — incrementing `processed` for `"tick"` events and `faults` for `"fault"` events — then returns the net score (`processed - faults`). Calling `step` before `initialize` short-circuits with `-1`, enforcing the mandatory lifecycle order.

### What to Test & How
- Verify `initialize()` returns `true` and transitions the object from uninitialized to ready — inspect the return value directly.
- Confirm `step("tick")` increments only `processed()` and that `step("fault")` increments only `faults()` — call each in isolation and assert both counters after each call.
- Validate the net score formula: apply the canonical sequence `{"tick","tick","fault","tick"}` and assert `processed()==3`, `faults()==1`, and the final return value of `step` equals `2`.
- Guard condition: call `step` on an uninitialized object and assert the return value is `-1` with counters unchanged at `0`.
- Unknown-event no-op: call `step("unknown_event")` on an initialized object and assert both counters remain `0` and the return value is `0`.
- Capture stdout and verify the console tag `[ACTIVE_OBJECT_PATTERN] processed=3 faults=1` appears after the canonical sequence.

### How the Test Cases Were Developed
TC-01 through TC-03 directly map to the three code branches in `step`: the pre-init guard, the `"tick"` branch, and the `"fault"` branch — one case each to confirm each branch executes independently. TC-04 exercises the accumulation path with a mixed sequence chosen to produce a non-trivial net score of 2, giving confidence that both counters are maintained independently. TC-05 targets the guard condition boundary (before vs. after `initialize`) and TC-06 targets the implicit `else` branch for unrecognized events, ensuring the function is a total function with no side-effects for unexpected input.

## :material-code-tags: Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Active Object Pattern baseline implementation.
     */

    #include <array>
    #include <cstdint>
    #include <iostream>
    #include <string_view>

    class ActiveObject {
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
        ActiveObject core;
        core.initialize();

        constexpr std::array<std::string_view, 4> kEvents{"tick", "tick", "fault", "tick"};
        for (const auto event : kEvents) {
            core.step(event);
        }

        std::cout << "[ACTIVE_OBJECT_PATTERN] processed=" << core.processed()
                  << " faults=" << core.faults() << "\n";
        return 0;
    }
    ```

=== "Example: Motor Control"
    ```cpp
    /**
     * Active Object Pattern example: Motor Control.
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

        std::cout << "Active Object Pattern | Motor Control | total=" << total
                  << " | module=ActiveObject\n";
        return 0;
    }
    ```

=== "Example: Telemetry"
    ```cpp
    /**
     * Active Object Pattern example: Telemetry.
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

        std::cout << "Active Object Pattern | Telemetry | total=" << total
                  << " | module=ActiveObject\n";
        return 0;
    }
    ```

=== "Example: Sensor Fusion"
    ```cpp
    /**
     * Active Object Pattern example: Sensor Fusion.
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

        std::cout << "Active Object Pattern | Sensor Fusion | total=" << total
                  << " | module=ActiveObject\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Active Object Pattern example: 1.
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

        std::cout << "Active Object Pattern | 1 | total=" << total
                  << " | module=ActiveObject\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Active Object Pattern example: 2.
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

        std::cout << "Active Object Pattern | 2 | total=" << total
                  << " | module=ActiveObject\n";
        return 0;
    }
    ```

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **Queue overflow under burst load**: a bounded queue will silently drop MethodRequests if the producer is faster than the Servant; always size the queue for worst-case burst and add back-pressure or overflow counters.
    - **Priority inversion**: if the Servant thread runs at a lower priority than its callers and shares a mutex with a higher-priority task, the caller can block indefinitely — use priority inheritance mutexes on RTOSes that support them.
    - **Forgetting `initialize()` before `step()`**: in real firmware the queue and thread must be created before any request is posted; missing this causes a null-pointer dereference or silent data loss.

!!! danger "Safety Risk"
    In ISO 26262 ASIL-D systems, an unserviced Active Object queue can starve safety-critical commands. If the Servant thread is not given a guaranteed execution window (e.g., by using a Rate-Monotonic scheduler with reserved bandwidth), missed torque or brake commands can cause vehicle runaway. Always assign the Servant a real-time priority and monitor queue depth as a health signal.

## :material-flask: Test Plan

## Overview
Implements the Active Object Pattern baseline via the `ActiveObject` class, which processes a stream of string events (`"tick"` and `"fault"`), incrementing separate counters and returning a net score of processed minus faults.

## Unit Under Test
- **File:** `active-object.cpp`
- **Pattern:** Active Object Pattern
- **Key Types/Functions:** `ActiveObject`, `ActiveObject::initialize`, `ActiveObject::step`, `ActiveObject::processed`, `ActiveObject::faults`

## Test Cases

### TC-01: Successful initialization returns true
- **Given:** A default-constructed `ActiveObject` (uninitialized)
- **When:** `initialize()` is called
- **Then:** Returns `true` and the object is considered initialized

### TC-02: Normal tick event increments processed counter
- **Given:** An initialized `ActiveObject` with `processed == 0`
- **When:** `step("tick")` is called
- **Then:** `processed()` returns `1` and `faults()` returns `0`

### TC-03: Fault event increments fault counter
- **Given:** An initialized `ActiveObject` with `faults == 0`
- **When:** `step("fault")` is called
- **Then:** `faults()` returns `1` and `processed()` remains `0`

### TC-04: Mixed event sequence produces correct net score
- **Given:** An initialized `ActiveObject`
- **When:** The event sequence `{"tick", "tick", "fault", "tick"}` is processed
- **Then:** `processed()` returns `3`, `faults()` returns `1`, and the final `step` return value is `2`

### TC-05: step returns -1 when called before initialize
- **Given:** A freshly constructed `ActiveObject` (not yet initialized)
- **When:** `step("tick")` is called
- **Then:** Returns `-1` and `processed()` and `faults()` both remain `0`

### TC-06: Unknown event string is silently ignored
- **Given:** An initialized `ActiveObject`
- **When:** `step("unknown_event")` is called
- **Then:** Returns `0` (processed - faults unchanged), `processed()` stays `0`, `faults()` stays `0`

## Edge Cases
- Calling `step` on an uninitialized object must return `-1` without mutating any counter
- Calling `initialize()` multiple times should be idempotent (stays initialized, counters unchanged)
- Event strings that are neither `"tick"` nor `"fault"` must not affect either counter
- All-fault sequence: `processed()` remains `0`, `faults()` equals the number of fault events

## Expected Outputs / Assertions
- `initialize()` returns `true`
- After `{"tick", "tick", "fault", "tick"}`: `processed() == 3`, `faults() == 1`
- `step` return value at end of canonical sequence equals `2` (`3 - 1`)
- Console output contains `[ACTIVE_OBJECT_PATTERN] processed=3 faults=1`
- `step` on uninitialized object returns `-1`

## :material-help-circle: Flashcards

???+ question "What is the Active Object pattern and why is it important in embedded systems?"
    The Active Object pattern gives each logical component its own private thread and message queue, separating method invocation (caller context) from method execution (object's own thread). In embedded systems this is critical because it lets high-priority ISR or control-loop tasks post commands without blocking while the commanded component (e.g., a motor driver or communication stack) processes them at a lower priority without introducing jitter into the caller.

???+ question "What are the real-time / memory constraints addressed by Active Object?"
    Memory: the queue must be statically allocated with a worst-case capacity — no dynamic allocation is acceptable in safety-critical firmware. Real-time: the Servant thread must have a bounded worst-case execution time (WCET) per request so that Rate-Monotonic Analysis (RMA) or Deadline-Monotonic Analysis can prove schedulability. Queue depth must be sized to absorb the maximum burst of requests between two consecutive Servant activations.

???+ question "How is Active Object implemented in an RTOS environment?"
    On FreeRTOS: create a static `StaticQueue_t` as the MethodRequest queue, create the Servant task with `xTaskCreateStatic`, and have callers post with `xQueueSendFromISR` (from ISR) or `xQueueSend` (from tasks). The Servant task loops on `xQueueReceive` with a timeout equal to the watchdog kick interval so the watchdog is serviced even when the queue is empty.

???+ question "What safety considerations apply to Active Object?"
    Per ISO 26262: (1) queue overflow must be detected and reported as a DTC (Diagnostic Trouble Code), not silently dropped; (2) the Servant thread must be supervised by a watchdog; (3) if requests are safety-critical (e.g., brake apply), the queue must be bounded and the overflow handling must transition to a safe state rather than discard the command; (4) shared state between Servant and callers must be protected with `std::atomic` or an RTOS mutex to prevent data corruption.

## :material-clipboard-check: Self Test

=== "Question 1"
    A CAN receive ISR needs to post parsed frames to an application task without blocking. The application task runs at a 10 ms period. Bursts of up to 20 frames can arrive within one period. What queue depth should you provision and why?

=== "Answer 1"
    Provision at least 20 entries (one per worst-case burst frame). Add a margin of 2x (40 entries) if the application task can miss one period due to higher-priority preemption. Log every overflow as a fault counter increment and assert it stays zero during system validation testing.

=== "Question 2"
    Your Active Object's Servant thread shares a data structure with a high-priority control task. The RTOS uses a non-priority-inheriting mutex. What failure mode can occur and how do you fix it?

=== "Answer 2"
    Priority inversion: the Servant (low priority) holds the mutex, the control task (high priority) blocks on it, and a medium-priority task preempts the Servant — the control task is effectively delayed by the medium task indefinitely. Fix by using a priority-inheritance mutex (`osMutexNew` with `osMutexPrioInherit` on CMSIS-RTOS2) or restructure so the Servant only writes to an atomic flag that the control task reads without a mutex.

## :material-check-circle: Summary

- Active Object separates method invocation from execution using a private queue and dedicated thread, enabling non-blocking async operations.
- The queue must be statically sized for worst-case burst load; overflow must be detected, not silently dropped.
- The Servant thread's WCET per request must be analyzable to guarantee schedulability under RMA/DMA.
- **Embedded tip:** Always pair an Active Object's Servant task with a logical watchdog channel — if the Servant stops draining the queue, the watchdog detects the stall and triggers a safe-state reaction before the queue overflows.
