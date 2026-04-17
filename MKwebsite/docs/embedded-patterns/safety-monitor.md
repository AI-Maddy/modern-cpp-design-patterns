# :material-shield-check: Safety Monitor Pattern

<div class="grid cards" markdown>
- :material-lightbulb-on: **Intuition** — An independent watchdog component observes the system's outputs and triggers a safe state when behavior deviates from specification.
- :material-vector-polyline: **Structure** — SafetyMonitor watches system state continuously → detects safe/unsafe → initiates shutdown or recovery action.
- :material-alert: **Pitfall** — A safety monitor that shares the same processor, stack, or memory with the component it monitors cannot detect all failure modes of that component.
- :material-check-circle: **Use When** — The system must meet functional safety requirements (ISO 26262 ASIL, IEC 62304 SIL) and needs an independent channel to enforce safe shutdown.
</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    A Safety Monitor is an independent component that observes the functional component's outputs, state, or behavior against defined safety invariants. When a deviation is detected — out-of-range sensor value, missing heartbeat, unexpected state transition — the monitor triggers a predefined safe state reaction: actuator disable, system reset, alert, or graceful shutdown. The monitor's independence from the monitored component is its defining property.

!!! success "Embedded Context"
    In ISO 26262 ASIL-D automotive systems, a dual-core lockstep processor (e.g., TI TMS570, Infineon AURIX TC3xx) runs two independent execution channels and a safety monitor compares their outputs cycle-by-cycle — any divergence triggers a safe state. In IEC 62304 medical devices, a watchdog task monitors that all safety-critical tasks complete within their deadline. In industrial safety PLCs (IEC 62061), safety functions are executed on a dedicated safety processor while a monitor on the main processor cross-checks results.

## :material-vector-polyline: Structure

```mermaid
flowchart TD
    A[Functional Component: sensor, actuator, algorithm] --> B{SafetyMonitor: observe outputs}
    B -->|output in range, heartbeat OK| C[Safe State: normal operation]
    B -->|output out of range| D[Unsafe: initiate safe state reaction]
    B -->|heartbeat missed| D
    B -->|unexpected state| D
    D --> E{Reaction type}
    E -->|recoverable fault| F[Fault Notification + degraded mode]
    E -->|unrecoverable fault| G[Immediate shutdown + reset]
    F --> H[Log DTC, notify fault manager]
    G --> I[Disable actuators, trigger watchdog reset]
```

## :material-book-open-variant: Pattern Analysis

### What This Pattern Does
The `SafetyMonitor` class implements the Safety Monitor Pattern baseline, tracking healthy check events (`step("tick")` — incrementing `processed`) and safety violations (`step("fault")` — incrementing `faults`). The net health score (`processed - faults`) quantifies system safety state. The pre-initialization guard returning `-1` models the requirement that the monitor must be armed — thresholds configured and channels enabled — before any safety check can be evaluated.

### What to Test & How
- Monitor arming: call `initialize()` and verify it returns `true`.
- Healthy check: `step("tick")` increments only `processed()`.
- Violation detected: `step("fault")` increments only `faults()`.
- Safety score accumulation: apply `{"tick","tick","fault","tick"}` and assert `processed()==3`, `faults()==1`, net score `==2`.
- Pre-arm guard: `step("tick")` before `initialize()` returns `-1` with counters at `0`.
- Unknown event: `step("alert")` leaves both counters at `0` and returns `0`.
- Console output: verify `[SAFETY_MONITOR_PATTERN] processed=3 faults=1`.

### How the Test Cases Were Developed
TC-01 through TC-03 cover each branch in `step`. TC-04 uses a mixed four-event sequence with net score `2` to confirm independent accumulation. The unknown event `"alert"` in TC-06 was chosen deliberately — alerts are a real safety monitor concept, and confirming this is dropped ensures the monitor does not conflate alert generation with primary check events. TC-05 tests the guard condition, critical since evaluating safety checks against an unconfigured monitor could produce false healthy readings.

## :material-code-tags: Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Safety Monitor Pattern baseline implementation.
     */

    #include <array>
    #include <cstdint>
    #include <iostream>
    #include <string_view>

    class SafetyMonitor {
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
        SafetyMonitor core;
        core.initialize();

        constexpr std::array<std::string_view, 4> kEvents{"tick", "tick", "fault", "tick"};
        for (const auto event : kEvents) {
            core.step(event);
        }

        std::cout << "[SAFETY_MONITOR_PATTERN] processed=" << core.processed()
                  << " faults=" << core.faults() << "\n";
        return 0;
    }
    ```

=== "Example: Fault Tree"
    ```cpp
    /**
     * Safety Monitor Pattern example: Fault Tree.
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

        std::cout << "Safety Monitor Pattern | Fault Tree | total=" << total
                  << " | module=SafetyMonitor\n";
        return 0;
    }
    ```

=== "Example: Range Check"
    ```cpp
    /**
     * Safety Monitor Pattern example: Range Check.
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

        std::cout << "Safety Monitor Pattern | Range Check | total=" << total
                  << " | module=SafetyMonitor\n";
        return 0;
    }
    ```

=== "Example: Sensor Validity"
    ```cpp
    /**
     * Safety Monitor Pattern example: Sensor Validity.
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

        std::cout << "Safety Monitor Pattern | Sensor Validity | total=" << total
                  << " | module=SafetyMonitor\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Safety Monitor Pattern example: 1.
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

        std::cout << "Safety Monitor Pattern | 1 | total=" << total
                  << " | module=SafetyMonitor\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Safety Monitor Pattern example: 2.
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

        std::cout << "Safety Monitor Pattern | 2 | total=" << total
                  << " | module=SafetyMonitor\n";
        return 0;
    }
    ```

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **Monitor not independent**: a safety monitor that runs in the same RTOS task as the functional component it monitors cannot detect task hangs, stack overflows, or scheduler failures in that task. The monitor must run independently — separate task, separate core, or hardware safety monitor (e.g., SHE module on AURIX).
    - **Checking at too low a frequency**: if the safety monitor samples the functional component every 100 ms but the functional component can produce a dangerous output within 10 ms, the monitor has a 100 ms detection gap — too large for many safety functions. Match the monitoring frequency to the fault response time requirement.
    - **Single-fault tolerance**: a safety monitor that can itself fail silently provides no fault tolerance. Test that the monitor detects its own initialization failure and reports it; on safety-critical systems, the monitor's health should be verified by a higher-level watchdog.

!!! danger "Safety Risk"
    An ISO 26262 ASIL-D electric power steering system requires the safety monitor to detect torque sensor faults within 5 ms and disable the EPS motor within 10 ms. If the safety monitor task is blocked by a lower-priority task holding a shared mutex, the 5 ms detection window is missed. The driver loses power steering for an unexpectedly long time. Safety monitors for ASIL-D must have the highest RTOS priority, must never hold shared resources that could be contended, and their execution must be independently verified by a hardware timing monitor.

## :material-flask: Test Plan

## Overview
Implements the Safety Monitor Pattern baseline via the `SafetyMonitor` class, which tracks monitored (processed) events and safety violations (faults), returning a net health score, with a guard against pre-initialization use.

## Unit Under Test
- **File:** `safety-monitor.cpp`
- **Pattern:** Safety Monitor Pattern
- **Key Types/Functions:** `SafetyMonitor`, `SafetyMonitor::initialize`, `SafetyMonitor::step`, `SafetyMonitor::processed`, `SafetyMonitor::faults`

## Test Cases

### TC-01: initialize() arms the monitor
- **Given:** Default-constructed `SafetyMonitor`
- **When:** `initialize()` called
- **Then:** Returns `true`

### TC-02: Tick event represents a healthy check passing
- **Given:** Initialized `SafetyMonitor`
- **When:** `step("tick")` called once
- **Then:** `processed() == 1`, `faults() == 0`

### TC-03: Fault event represents a safety violation
- **Given:** Initialized `SafetyMonitor`
- **When:** `step("fault")` called once
- **Then:** `faults() == 1`, `processed() == 0`

### TC-04: Canonical mixed sequence yields correct safety score
- **Given:** Initialized `SafetyMonitor`
- **When:** `{"tick", "tick", "fault", "tick"}` processed
- **Then:** `processed() == 3`, `faults() == 1`, net health score `== 2`

### TC-05: step before initialize returns -1
- **Given:** Uninitialized `SafetyMonitor`
- **When:** `step("tick")` called
- **Then:** Returns `-1`; counters remain `0`

### TC-06: Unknown event does not affect safety counters
- **Given:** Initialized `SafetyMonitor`
- **When:** `step("alert")` called
- **Then:** Both counters remain `0`, returns `0`

## Edge Cases
- Safety monitors in real systems may trigger protective actions (e.g., shutdown) when faults exceed a threshold; this baseline only counts
- Consecutive fault events drive the net health score negative; callers must interpret negative values as degraded-safety state
- `initialize()` called repeatedly must be idempotent

## Expected Outputs / Assertions
- After canonical sequence: `processed() == 3`, `faults() == 1`
- Console output: `[SAFETY_MONITOR_PATTERN] processed=3 faults=1`
- Uninitialized `step` returns `-1`

## :material-help-circle: Flashcards

???+ question "What is the Safety Monitor pattern and why is it important in embedded systems?"
    A Safety Monitor is an independent component that continuously observes a functional component's behavior and triggers a safe state when deviations are detected. It is fundamental to ISO 26262, IEC 62304, and IEC 62061 functional safety compliance: the standard requires independent monitoring channels with sufficient diagnostic coverage to detect hardware and software faults before they lead to a hazardous event.

???+ question "What are the real-time / memory constraints addressed by Safety Monitor?"
    The monitor's fault detection time (FDT) must be shorter than the fault-tolerant time interval (FTTI) specified in the hazard analysis. For ASIL-D automotive systems the FTTI may be as short as 10 ms, requiring the monitor to run every 1–5 ms with a detection latency bounded by the RTOS scheduler. Memory: the monitor should have a private memory region (MPU-protected) that the functional component cannot corrupt.

???+ question "How is Safety Monitor implemented in an RTOS environment?"
    The monitor runs as the highest-priority RTOS task. It subscribes to health signals from functional components (queue-based heartbeats, output value ranges, state machine consistency tokens). On each activation, it evaluates all checks within a fixed time budget. On violation, it calls the safe state API (actuator disable, relay open, watchdog force-reset) before the next scheduler tick. Use `vTaskDelayUntil` for precise periodic activation.

???+ question "What safety considerations apply to Safety Monitor?"
    (1) Independence: the monitor must run on a separate execution context from the monitored component. For ASIL-D, a separate hardware core is required. (2) Self-test: the monitor must test its own ability to detect faults — inject known faults in a factory test mode and verify the monitor reacts correctly. (3) Diagnostic coverage: ISO 26262 requires DC ≥ 99% for ASIL-D; document which specific fault types the monitor detects. (4) The monitor's safe state action itself must be fail-safe — a monitor that hangs during fault reaction is worse than no monitor.

## :material-clipboard-check: Self Test

=== "Question 1"
    A battery management system (BMS) safety monitor checks cell voltage every 10 ms. The requirement is to detect an overvoltage fault within 50 ms. A single-fault tolerant design requires two consecutive fault readings before triggering a shutdown. Is the timing requirement met?

=== "Answer 1"
    Two consecutive 10 ms checks = 20 ms detection time. Adding one 10 ms execution period for the shutdown action = 30 ms total response time. This is within the 50 ms requirement with 20 ms margin. However, if the monitoring task can be preempted for up to 15 ms by higher-priority tasks, worst-case response is 10 + 10 + 10 (preemption during first check) + 15 (preemption during shutdown) = 45 ms. Still within 50 ms, but only with 5 ms margin — increase the monitoring priority or tighten the preemption bound.

=== "Question 2"
    Your safety monitor runs on the same ARM Cortex-M4 core as the functional software. The functional software enters an infinite loop due to a bug. Will the safety monitor still execute? What is a better architecture?

=== "Answer 2"
    No — if the functional software runs at equal or higher priority and loops without blocking, the RTOS scheduler never preempts it to run the safety monitor. The monitor is starved. Better architecture: (1) Run the safety monitor at the highest FreeRTOS priority — any looping lower-priority task will be preempted by the monitor's periodic timer callback. (2) For highest assurance: run the safety monitor on a separate hardware core (AURIX dual-core lockstep, TMS570 CPU1/CPU2) or in an independent hardware safety module (SHE/HSM). The functional software's bug then cannot prevent the monitor from executing.

## :material-check-circle: Summary

- Safety Monitor provides independent fault detection with a safe state reaction, essential for functional safety certification.
- The monitor must be truly independent from the monitored component — separate task, separate priority, ideally separate core.
- Fault detection time must be shorter than the fault-tolerant time interval specified in the safety case.
- **Embedded tip:** Implement a "safety baton" protocol: each monitored task must write a unique token to a monitor register within its period. The safety monitor validates the token each cycle. A missing or incorrect token indicates the task has hung, been corrupted, or is running late — triggering fault reaction without waiting for an incorrect output value.
