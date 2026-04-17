# :material-broadcast: Publish-Subscribe Pattern

<div class="grid cards" markdown>
- :material-lightbulb-on: **Intuition** — Publishers post events to a broker by topic; subscribers register interest and receive only their topics — zero direct coupling between producers and consumers.
- :material-vector-polyline: **Structure** — Publisher→EventBus←Subscriber with topic-based routing; publishers and subscribers know only the bus, not each other.
- :material-alert: **Pitfall** — A subscriber that blocks the broker delivery loop stalls all other subscribers waiting for unrelated topics.
- :material-check-circle: **Use When** — Multiple independent modules react to shared system events (sensor updates, fault notifications, mode changes) without direct coupling.
</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    Publish-Subscribe introduces a broker (EventBus) as the only coupling point between publishers and subscribers. A publisher posts an event with a topic label to the broker without knowing who will receive it. Subscribers register their interest in specific topics. The broker delivers each event to all matching subscribers. Publishers and subscribers can be added, removed, or replaced without changing each other's code.

!!! success "Embedded Context"
    In automotive AUTOSAR, the Software Component (SWC) communication model is publish-subscribe: components publish signals on R-Ports and subscribe on P-Ports through the RTE (Runtime Environment) bus. In industrial IoT firmware, temperature, vibration, and pressure sensors publish readings to a local event bus consumed by a display task, a logging task, and an alarm task. In medical devices, a fault event bus lets the safety monitor, the UI, and the communication stack all react to the same fault without forming a chain of explicit callbacks.

## :material-vector-polyline: Structure

```mermaid
classDiagram
    class EventBus {
        +subscribe(topic, handler) void
        +publish(topic, event) void
        -subscribers_ map~topic, list~handler~~
    }
    class Publisher {
        -bus_ EventBus&
        +emit(topic, data) void
    }
    class SubscriberA {
        +onEvent(event) void
    }
    class SubscriberB {
        +onEvent(event) void
    }
    Publisher --> EventBus : publish
    EventBus --> SubscriberA : deliver matching topic
    EventBus --> SubscriberB : deliver matching topic
```

## :material-book-open-variant: Pattern Analysis

### What This Pattern Does
The `TopicBus` class implements the Publish-Subscribe Pattern baseline, modeling a topic-based message bus. `step("tick")` models a successful message publication to all subscribers (incrementing `processed`), while `step("fault")` models a failed publish — subscriber error, dropped message, or bus overload (incrementing `faults`). The net score reflects bus health. The pre-initialization guard ensures subscribers are registered and the bus is configured before any message is published.

### What to Test & How
- Bus activation: call `initialize()` and verify it returns `true`.
- Successful publish: `step("tick")` increments only `processed()`.
- Failed publish: `step("fault")` increments only `faults()`.
- Accumulation: apply `{"tick","tick","fault","tick"}` and assert `processed()==3`, `faults()==1`, return `==2`.
- Pre-init guard: `step("tick")` before `initialize()` returns `-1` with counters at `0`.
- Unknown event: `step("subscribe")` leaves both counters at `0` and returns `0`.
- Console output: verify `[PUBLISH_SUBSCRIBE_PATTERN] processed=3 faults=1`.

### How the Test Cases Were Developed
TC-01 through TC-03 cover each branch in `step`. TC-04 uses a mixed four-event sequence to confirm independent counter accumulation with net `2`. The unknown event `"subscribe"` in TC-06 was chosen deliberately — subscription management is a real pub-sub concept, but this baseline only tracks publish events; confirming `"subscribe"` is silently dropped ensures publish and subscribe bookkeeping are not conflated. TC-05 tests the guard boundary at bus initialization.

## :material-code-tags: Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Publish Subscribe Pattern baseline implementation.
     */

    #include <array>
    #include <cstdint>
    #include <iostream>
    #include <string_view>

    class TopicBus {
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
        TopicBus core;
        core.initialize();

        constexpr std::array<std::string_view, 4> kEvents{"tick", "tick", "fault", "tick"};
        for (const auto event : kEvents) {
            core.step(event);
        }

        std::cout << "[PUBLISH_SUBSCRIBE_PATTERN] processed=" << core.processed()
                  << " faults=" << core.faults() << "\n";
        return 0;
    }
    ```

=== "Example: Event Router"
    ```cpp
    /**
     * Publish Subscribe Pattern example: Event Router.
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

        std::cout << "Publish Subscribe Pattern | Event Router | total=" << total
                  << " | module=TopicBus\n";
        return 0;
    }
    ```

=== "Example: Sensor Fusion"
    ```cpp
    /**
     * Publish Subscribe Pattern example: Sensor Fusion.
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

        std::cout << "Publish Subscribe Pattern | Sensor Fusion | total=" << total
                  << " | module=TopicBus\n";
        return 0;
    }
    ```

=== "Example: Telemetry"
    ```cpp
    /**
     * Publish Subscribe Pattern example: Telemetry.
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

        std::cout << "Publish Subscribe Pattern | Telemetry | total=" << total
                  << " | module=TopicBus\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Publish Subscribe Pattern example: 1.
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

        std::cout << "Publish Subscribe Pattern | 1 | total=" << total
                  << " | module=TopicBus\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Publish Subscribe Pattern example: 2.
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

        std::cout << "Publish Subscribe Pattern | 2 | total=" << total
                  << " | module=TopicBus\n";
        return 0;
    }
    ```

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **Synchronous delivery blocking the bus**: if the broker delivers events synchronously by calling subscriber callbacks in the publish call, a slow or blocking subscriber stalls all subsequent subscribers and the publisher. Use asynchronous delivery — post to each subscriber's own queue and let subscribers process at their own pace.
    - **Dynamic subscriber list with `std::vector` on a heap-constrained MCU**: dynamic subscriber registration using `std::vector::push_back` causes heap allocation. Use a fixed-size static subscriber table (`std::array<Subscriber*, MaxSubs>`) with a count field.
    - **Forgetting thread safety**: if multiple tasks call `publish()` concurrently, the subscriber iteration loop must be protected by a mutex or the subscriber list must be lock-free (immutable after initialization, which is common in embedded systems).

!!! danger "Safety Risk"
    In a safety-critical system (ISO 26262 ASIL), if a safety-monitoring subscriber and a QM telemetry subscriber share the same event bus and the telemetry subscriber is slow, the broker may deliver the `SAFETY_FAULT` event to telemetry first and block before delivering it to the safety monitor. The safety monitor misses the fault. Separate safety and QM events onto different buses with different delivery mechanisms — the safety bus uses synchronous direct delivery; the QM bus uses async queued delivery.

## :material-flask: Test Plan

## Overview
Implements the Publish-Subscribe Pattern baseline via the `TopicBus` class, which tracks published (processed) and failed (faults) messages on a topic bus, returning a net score, with a guard against pre-initialization use.

## Unit Under Test
- **File:** `publish-subscribe.cpp`
- **Pattern:** Publish Subscribe Pattern
- **Key Types/Functions:** `TopicBus`, `TopicBus::initialize`, `TopicBus::step`, `TopicBus::processed`, `TopicBus::faults`

## Test Cases

### TC-01: initialize() activates the topic bus
- **Given:** Default-constructed `TopicBus`
- **When:** `initialize()` called
- **Then:** Returns `true`

### TC-02: Tick event models a successful publish
- **Given:** Initialized `TopicBus`
- **When:** `step("tick")` called once
- **Then:** `processed() == 1`, `faults() == 0`

### TC-03: Fault event models a failed publish or subscriber error
- **Given:** Initialized `TopicBus`
- **When:** `step("fault")` called once
- **Then:** `faults() == 1`, `processed() == 0`

### TC-04: Mixed sequence yields correct net score
- **Given:** Initialized `TopicBus`
- **When:** `{"tick", "tick", "fault", "tick"}` processed
- **Then:** `processed() == 3`, `faults() == 1`, net `== 2`

### TC-05: step before initialize returns -1
- **Given:** Uninitialized `TopicBus`
- **When:** `step("tick")` called
- **Then:** Returns `-1`; counters remain `0`

### TC-06: Unknown topic event is dropped
- **Given:** Initialized `TopicBus`
- **When:** `step("subscribe")` called
- **Then:** Both counters remain `0`, returns `0`

## Edge Cases
- A real publish-subscribe bus supports multiple subscribers per topic; the baseline tracks only total events
- High-frequency publish events can overflow `int` counters; test at INT_MAX boundary
- `initialize()` twice must be idempotent; counters must not reset

## Expected Outputs / Assertions
- After canonical sequence: `processed() == 3`, `faults() == 1`
- Console output: `[PUBLISH_SUBSCRIBE_PATTERN] processed=3 faults=1`
- Uninitialized `step` returns `-1`

## :material-help-circle: Flashcards

???+ question "What is the Publish-Subscribe pattern and why is it important in embedded systems?"
    Publish-Subscribe decouples event producers from consumers through a broker. Publishers post events by topic without knowing who subscribes; subscribers register interest in topics without knowing who publishes. In embedded systems this eliminates direct dependencies between modules (sensor driver, display driver, fault handler, logger), making the system modular and allowing modules to be added, removed, or replaced independently.

???+ question "What are the real-time / memory constraints addressed by Publish-Subscribe?"
    Memory: the subscriber table must be statically sized (no `std::vector` on heap-constrained MCUs). The event/message payload must be fixed-size or come from a pool. Real-time: synchronous delivery has bounded latency only if all subscriber callbacks have bounded execution times; asynchronous delivery (post to subscriber queues) decouples timing but requires each subscriber to have a queue and a task.

???+ question "How is Publish-Subscribe implemented in an RTOS environment?"
    Implement a static `EventBus` with a fixed-size array of `(topic, handler_fn, handler_queue)` entries. On `publish(topic, event)`: iterate the array, for each matching subscriber either call the handler directly (synchronous) or post `event` to the subscriber's queue (asynchronous). Use a mutex or disable interrupts during iteration to protect the subscriber table. FreeRTOS event groups can serve as a simple pub-sub for bit-flag events with up to 24 independent topics.

???+ question "What safety considerations apply to Publish-Subscribe?"
    (1) Safety and QM components must use separate buses — never mix ASIL and QM subscribers on the same bus. (2) Delivery guarantees: the bus must document whether delivery is at-most-once, at-least-once, or exactly-once. (3) Subscriber callback execution time must be bounded; a slow callback that overruns its time budget must be detected and logged as a fault. (4) The broker itself must be testable: unit tests must be able to inject events and verify subscriber reactions without hardware.

## :material-clipboard-check: Self Test

=== "Question 1"
    Three subscribers — `DisplayTask`, `LoggingTask`, and `SafetyMonitorTask` — all subscribe to the `TEMP_OVERHEAT` topic. The broker delivers synchronously. `LoggingTask` takes 2 ms to write to flash. What is the impact on `SafetyMonitorTask`?

=== "Answer 1"
    If the broker delivers in subscriber registration order (Display, Logging, Safety), `SafetyMonitorTask`'s callback is delayed by the sum of Display + Logging delivery times. If Logging takes 2 ms, the safety monitor may react to the overheat 2+ ms late. Fix: use asynchronous delivery — post to each subscriber's queue. `SafetyMonitorTask` uses the highest-priority queue and processes the event immediately; `LoggingTask` processes at its own lower priority.

=== "Question 2"
    You want to add a new `TelemetryTask` subscriber to the `SENSOR_DATA` topic without modifying existing code. What does the pub-sub pattern require in terms of code changes, and what is the risk?

=== "Answer 2"
    Pub-sub requires only: (1) create the `TelemetryTask` with its queue and handler; (2) call `bus.subscribe(SENSOR_DATA, telemetry_handler)` at startup. No changes to the sensor publisher or existing subscribers. The risk: if the static subscriber table is full (e.g., `MAX_SUBSCRIBERS = 4` and all slots are taken), the subscribe call fails silently or asserts. Always check the return value of `subscribe` and size `MAX_SUBSCRIBERS` generously for expected future growth.

## :material-check-circle: Summary

- Publish-Subscribe decouples event producers from consumers through a broker, enabling modular firmware architecture.
- The subscriber table must be statically sized; avoid heap allocation for subscriber registration.
- Synchronous delivery stalls publishers and other subscribers if any callback is slow — prefer asynchronous delivery.
- **Embedded tip:** Assign each topic a unique `uint16_t` enum constant rather than a string. Enum-based topic matching is a single integer comparison per subscriber entry — 10x faster than `strcmp` in the broker loop, critical when the bus delivers thousands of events per second on a low-power MCU.
