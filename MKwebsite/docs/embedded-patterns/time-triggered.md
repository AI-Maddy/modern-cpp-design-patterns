# :material-clock-time-eight: Time-Triggered Architecture

<div class="grid cards" markdown>
- :material-lightbulb-on: **Intuition** — Replace unpredictable event-driven scheduling with a fixed cyclic table: every task runs at a pre-assigned time slot, every cycle, with zero jitter.
- :material-vector-polyline: **Structure** — Hardware timer → Scheduler dispatches task from static slot table → task executes → returns before next slot.
- :material-alert: **Pitfall** — A task that overruns its time slot corrupts the schedule for all subsequent slots in the cycle — every task must have a proven WCET shorter than its slot.
- :material-check-circle: **Use When** — Hard real-time systems require deterministic, jitter-free execution and analyzable worst-case timing (avionics DO-178C, automotive AUTOSAR TT).
</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    In a Time-Triggered Architecture (TTA), a hardware timer generates a periodic interrupt at a fixed rate (the base tick). A static dispatch table maps each tick count to the task that should run in that slot. Tasks are cooperative — they run to completion within their slot and never preempt each other. This gives the system perfectly deterministic, analyzable timing with zero scheduling jitter.

!!! success "Embedded Context"
    TTA is the architecture of choice for avionics (DO-178C DAL-A), automotive safety (AUTOSAR Classic CP with ScheduleTable), and industrial control (IEC 61784). TT-Ethernet (SAE AS6802) and FlexRay (ISO 17458) are communication protocols built on the same principle. An AUTOSAR ScheduleTable maps OS counter ticks to `ActivateTask` / `SetEvent` actions, creating a pure time-triggered dispatch. In bare-metal automotive ECUs (pre-RTOS), a cyclic executive with a 1 ms base timer and 1/10/100 ms task slots is the standard TTA implementation.

## :material-vector-polyline: Structure

```mermaid
flowchart TD
    A[Hardware Timer: 1 ms tick interrupt] --> B[Scheduler ISR: increment tick counter]
    B --> C{Lookup schedule table at tick mod cycle_length}
    C -->|slot 0 - 1ms| D[CommTask: process CAN]
    C -->|slot 1 - 2ms| E[SensorTask: read ADC]
    C -->|slot 2 - 5ms| F[ControlTask: PID compute]
    C -->|slot 3 - 10ms| G[DiagTask: log DTC]
    C -->|slot 4 - 100ms| H[UITask: update display]
    D --> I{Task overran slot?}
    I -->|Yes| J[Fault: overrun counter++]
    I -->|No| K[Idle until next tick]
```

## :material-book-open-variant: Pattern Analysis

### What This Pattern Does
The `TimeTriggeredKernel` class implements the Time-Triggered Architecture baseline, simulating a cooperative scheduler where tasks execute in fixed time slots. `step("tick")` models a time slot that was successfully dispatched and completed (incrementing `processed`), while `step("fault")` models a missed or overrun time slot — a deadline violation (incrementing `faults`). The net score quantifies scheduler reliability. The pre-initialization guard returning `-1` models the requirement that the kernel must be configured with a static schedule table before any time slot can be activated.

### What to Test & How
- Kernel start: call `initialize()` and verify it returns `true`.
- Successful slot: `step("tick")` increments only `processed()`.
- Overrun/missed slot: `step("fault")` increments only `faults()`.
- Accumulation: apply `{"tick","tick","fault","tick"}` and assert `processed()==3`, `faults()==1`, return `==2`.
- Pre-init guard: `step("tick")` before `initialize()` returns `-1` with counters at `0`.
- Unknown event: `step("schedule")` leaves both counters at `0` and returns `0`.
- Console output: verify `[TIME_TRIGGERED_ARCHITECTURE] processed=3 faults=1`.

### How the Test Cases Were Developed
TC-01 through TC-03 cover each branch in `step`. TC-04 uses a mixed sequence confirming independent counter accumulation with net score `2`. The unknown event `"schedule"` in TC-06 was chosen because scheduling is a real TTA concept; confirming it is silently dropped ensures the kernel does not conflate schedule-management events with slot execution events. TC-05 tests the pre-init guard — in real TTA systems, executing a task before the schedule table is loaded produces undefined behavior.

## :material-code-tags: Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Time Triggered Architecture baseline implementation.
     */

    #include <array>
    #include <cstdint>
    #include <iostream>
    #include <string_view>

    class TimeTriggeredKernel {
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
        TimeTriggeredKernel core;
        core.initialize();

        constexpr std::array<std::string_view, 4> kEvents{"tick", "tick", "fault", "tick"};
        for (const auto event : kEvents) {
            core.step(event);
        }

        std::cout << "[TIME_TRIGGERED_ARCHITECTURE] processed=" << core.processed()
                  << " faults=" << core.faults() << "\n";
        return 0;
    }
    ```

=== "Example: Automotive"
    ```cpp
    /**
     * Time Triggered Architecture example: Automotive.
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

        std::cout << "Time Triggered Architecture | Automotive | total=" << total
                  << " | module=TimeTriggeredKernel\n";
        return 0;
    }
    ```

=== "Example: Safety Loop"
    ```cpp
    /**
     * Time Triggered Architecture example: Safety Loop.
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

        std::cout << "Time Triggered Architecture | Safety Loop | total=" << total
                  << " | module=TimeTriggeredKernel\n";
        return 0;
    }
    ```

=== "Example: Scheduler"
    ```cpp
    /**
     * Time Triggered Architecture example: Scheduler.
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

        std::cout << "Time Triggered Architecture | Scheduler | total=" << total
                  << " | module=TimeTriggeredKernel\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Time Triggered Architecture example: 1.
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

        std::cout << "Time Triggered Architecture | 1 | total=" << total
                  << " | module=TimeTriggeredKernel\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Time Triggered Architecture example: 2.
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

        std::cout << "Time Triggered Architecture | 2 | total=" << total
                  << " | module=TimeTriggeredKernel\n";
        return 0;
    }
    ```

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **Task overrun**: a task that takes longer than its slot corrupts the schedule for all tasks in the remainder of the cycle. Every task's WCET must be measured on hardware under worst-case conditions (cache cold, maximum interrupt load) and proven shorter than the slot duration with margin.
    - **No interrupt handling slots**: TTA is cooperative — interrupts are typically deferred until the next idle gap or handled via dedicated interrupt slots in the schedule. Failing to reserve interrupt handling time causes interrupts to pile up and be missed.
    - **Confusing base tick with task period**: if the base tick is 1 ms and a task has period 10 ms, the task's slot appears every 10th tick in the schedule table — not every tick. Misassigning a task to the wrong slot shifts its execution time by one tick period, breaking timing relationships with other tasks.

!!! danger "Safety Risk"
    In avionics DO-178C DAL-A, a time-triggered partition schedule is safety-critical. A task that exceeds its partition time window on a VxWorks 653 or LynxOS-178 RTOS is forcibly terminated by the hypervisor and the partition enters a recovery mode. If the safety-critical navigation computation is cut short by a partition overrun, the aircraft receives incorrect guidance data. WCETs must be proven by static analysis (AbsInt aiT) or measured exhaustively — not estimated or measured on a best-case run.

## :material-flask: Test Plan

## Overview
Implements the Time-Triggered Architecture baseline via the `TimeTriggeredKernel` class, which simulates a scheduler that processes periodic tick events and fault events, tracking counts and returning a net score, with a guard against pre-initialization use.

## Unit Under Test
- **File:** `tta.cpp`
- **Pattern:** Time Triggered Architecture
- **Key Types/Functions:** `TimeTriggeredKernel`, `TimeTriggeredKernel::initialize`, `TimeTriggeredKernel::step`, `TimeTriggeredKernel::processed`, `TimeTriggeredKernel::faults`

## Test Cases

### TC-01: initialize() starts the kernel
- **Given:** Default-constructed `TimeTriggeredKernel`
- **When:** `initialize()` called
- **Then:** Returns `true`

### TC-02: Tick event represents a scheduled time slot execution
- **Given:** Initialized `TimeTriggeredKernel`
- **When:** `step("tick")` called once
- **Then:** `processed() == 1`, `faults() == 0`

### TC-03: Fault event represents a missed or overrun time slot
- **Given:** Initialized `TimeTriggeredKernel`
- **When:** `step("fault")` called once
- **Then:** `faults() == 1`, `processed() == 0`

### TC-04: Canonical mixed sequence produces correct scheduler state
- **Given:** Initialized `TimeTriggeredKernel`
- **When:** `{"tick", "tick", "fault", "tick"}` processed
- **Then:** `processed() == 3`, `faults() == 1`, net `== 2`

### TC-05: step before initialize returns -1
- **Given:** Uninitialized `TimeTriggeredKernel`
- **When:** `step("tick")` called
- **Then:** Returns `-1`; counters remain `0`

### TC-06: Unknown event is silently ignored
- **Given:** Initialized `TimeTriggeredKernel`
- **When:** `step("schedule")` called
- **Then:** Both counters remain `0`, returns `0`

## Edge Cases
- TTA systems have strictly periodic task schedules; the baseline does not enforce timing
- Deadline violations in real TTA would trigger safety reactions; the baseline uses `"fault"` as a generic overrun signal
- `initialize()` twice must be idempotent; counters must not reset

## Expected Outputs / Assertions
- After canonical sequence: `processed() == 3`, `faults() == 1`
- Console output: `[TIME_TRIGGERED_ARCHITECTURE] processed=3 faults=1`
- Uninitialized `step` returns `-1`

## :material-help-circle: Flashcards

???+ question "What is Time-Triggered Architecture and why is it important in embedded systems?"
    TTA replaces dynamic event-driven scheduling with a static cyclic schedule where every task runs at pre-assigned time slots, driven by a hardware timer. This eliminates scheduling jitter, makes WCET analysis tractable, and satisfies certification requirements (DO-178C, AUTOSAR TT, IEC 61784) that demand analyzable worst-case timing. It is the architecture of choice for avionics, safety-critical automotive (ABS, EPS, airbag), and industrial automation.

???+ question "What are the real-time / memory constraints addressed by Time-Triggered Architecture?"
    Memory: the schedule table is a static ROM array of `{tick_offset, task_function_ptr, period}` entries — zero dynamic allocation. CPU: total utilization must be provably below 100%: sum of (WCET_i / period_i) < 1 for all tasks. Real-time: task jitter is zero (activation is hardware timer-driven); slot overruns are detectable by monitoring the timer at task exit.

???+ question "How is Time-Triggered Architecture implemented in an RTOS environment?"
    AUTOSAR Classic CP: define an `OsScheduleTable` with `OsScheduleTableExpiryPoint` entries mapping timer ticks to `ActivateTask` / `SetEvent` actions. Bare-metal: implement a 1 ms timer ISR that indexes into a `static const SlotEntry schedule_table[]` and calls `schedule_table[tick % cycle_length].task_fn()`. Measure WCET of each task function on hardware with worst-case inputs using DWT cycle counter.

???+ question "What safety considerations apply to Time-Triggered Architecture?"
    (1) WCET proof: every task's execution time must be proven (measured or statically analyzed) shorter than its slot. (2) Overrun detection: measure timer at task entry and exit; if exit time > slot end time, increment overrun counter and trigger safe state. (3) Jitter monitoring: verify activation jitter (time between scheduled activation and actual activation) is within specification. (4) For DO-178C DAL-A: WCET analysis must use a qualified tool (AbsInt aiT, OTAWA) and the analysis must be reviewed as part of the safety case.

## :material-clipboard-check: Self Test

=== "Question 1"
    A TTA has a 1 ms base tick and a 10 ms major cycle. Tasks: CommTask WCET=0.2 ms period=1 ms, SensorTask WCET=0.5 ms period=2 ms, ControlTask WCET=0.8 ms period=5 ms. Total slot allocation in a 10 ms cycle?

=== "Answer 1"
    CommTask: 10 × 0.2 ms = 2 ms total. SensorTask: 5 × 0.5 ms = 2.5 ms total. ControlTask: 2 × 0.8 ms = 1.6 ms total. Total task time: 6.1 ms out of 10 ms cycle = 61% utilization. Remaining 3.9 ms is idle / interrupt handling time. This is a valid TTA schedule.

=== "Question 2"
    During system integration testing, the ControlTask occasionally overruns its 1 ms slot by 200 µs. The base tick is 1 ms. What is the consequence and how do you fix it?

=== "Answer 2"
    A 200 µs overrun means the task still executes when the next 1 ms tick fires, causing the CommTask scheduled in the next slot to be delayed by 200 µs (or skipped entirely if the overrun is longer than the CommTask slot). This disrupts the CAN communication timing. Fix options: (1) Profile and optimize ControlTask to stay within WCET budget. (2) Increase the base tick to 2 ms to give more slack in each slot. (3) Detect the overrun with a timer check at the end of the ControlTask and transition to a degraded safe mode if overruns exceed a threshold.

## :material-check-circle: Summary

- TTA provides deterministic, jitter-free scheduling by mapping tasks to fixed timer-driven slots in a static dispatch table.
- Every task's WCET must be measured and proven shorter than its allocated slot — overruns corrupt the entire schedule.
- Total CPU utilization (sum of WCET_i/period_i) must be provably below 100% with margin for interrupt handling.
- **Embedded tip:** For bare-metal TTA on Cortex-M, use the DWT cycle counter (`DWT->CYCCNT`) to timestamp task entry and exit in every slot. Log the maximum observed execution time per task and assert it stays below the slot budget. This catches WCET regressions automatically as new code is added across releases.
