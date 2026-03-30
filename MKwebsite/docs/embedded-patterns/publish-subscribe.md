# Publish-Subscribe Pattern

## Pattern Analysis & Test Strategy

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

## Implementation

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

## Test Plan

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
