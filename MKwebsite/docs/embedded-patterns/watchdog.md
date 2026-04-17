# :material-dog: Watchdog Supervision Pattern

<div class="grid cards" markdown>
- :material-lightbulb-on: **Intuition** — The application must periodically prove it is alive by kicking a timer; if it stops kicking, the hardware resets the system automatically.
- :material-vector-polyline: **Structure** — Application kicks watchdog → WDT resets its countdown timer → if not kicked within timeout → hardware reset.
- :material-alert: **Pitfall** — Kicking the watchdog unconditionally in an ISR or idle hook defeats its purpose — the watchdog must only be kicked when the application has verified it is in a healthy state.
- :material-check-circle: **Use When** — Any system that must recover autonomously from software hangs, deadlocks, or runaway loops — required by most functional safety standards.
</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    A watchdog timer is a hardware countdown that triggers a system reset if it is not periodically "kicked" (cleared/refreshed) by software. The application proves it is alive and executing its main path by kicking the watchdog at regular intervals. If the application hangs — infinite loop, deadlock, stack overflow — it stops kicking, the watchdog expires, and the hardware forces a reset. This provides autonomous recovery without any external intervention.

!!! success "Embedded Context"
    Every production embedded system uses a watchdog. STM32 has an Independent Watchdog (IWDG) clocked from the LSI oscillator — it runs even if the main clock fails. NXP S32K has a Software Watchdog (SWT) and the System Basis Chip (SBC) on CAN nodes implements an external watchdog over SPI. ISO 26262 ASIL-D systems use windowed watchdogs (must kick within a specific time window — neither too early nor too late) to detect both stuck code and runaway loops. FreeRTOS `xTaskGetTickCount` is used to implement software watchdog channels that monitor individual task health.

## :material-vector-polyline: Structure

```mermaid
sequenceDiagram
    participant App as Application Task
    participant WDT as Watchdog Timer (Hardware)
    participant RST as Reset Controller

    loop Every N ms (before timeout T)
        App->>App: verify healthy state
        App->>WDT: kick (clear countdown)
        WDT-->>WDT: restart countdown from T
    end

    note over App: Application hangs / deadlocks

    WDT->>WDT: countdown reaches zero
    WDT->>RST: assert reset signal
    RST->>App: hardware reset - system restarts
```

## :material-book-open-variant: Pattern Analysis

### What This Pattern Does
The `WatchdogSupervisor` class implements the Watchdog Supervision Pattern baseline, tracking successful watchdog kicks (`step("tick")` — incrementing `processed`) and missed kicks (`step("fault")` — incrementing `faults`). A missed kick in real systems triggers a hardware reset; the baseline only counts misses, returning the net supervision score. The pre-initialization guard returning `-1` models the requirement that the watchdog must be configured and started before any supervised entity can register.

### What to Test & How
- Supervisor activation: call `initialize()` and verify it returns `true`.
- Successful kick: `step("tick")` increments only `processed()`.
- Missed kick: `step("fault")` increments only `faults()`.
- Health score: apply `{"tick","tick","fault","tick"}` and assert `processed()==3`, `faults()==1`, return `==2`.
- Pre-init guard: `step("tick")` before `initialize()` returns `-1` with counters at `0`.
- Unknown event: `step("timeout")` leaves both counters at `0` and returns `0`.
- Console output: verify `[WATCHDOG_SUPERVISION_PATTERN] processed=3 faults=1`.

### How the Test Cases Were Developed
TC-01 through TC-03 cover each branch in `step`. TC-04 uses a mixed four-event sequence with net score `2` to confirm independent accumulation. The unknown event `"timeout"` in TC-06 was chosen deliberately — watchdog timeouts are a real concept, but the baseline tracks only kick events; confirming it is dropped ensures timeouts are not counted as misses. TC-05 tests the guard boundary, which in real watchdog systems prevents registering a supervised entity before the watchdog timer is running.

## :material-code-tags: Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Watchdog Supervision Pattern baseline implementation.
     */

    #include <array>
    #include <cstdint>
    #include <iostream>
    #include <string_view>

    class WatchdogSupervisor {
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
        WatchdogSupervisor core;
        core.initialize();

        constexpr std::array<std::string_view, 4> kEvents{"tick", "tick", "fault", "tick"};
        for (const auto event : kEvents) {
            core.step(event);
        }

        std::cout << "[WATCHDOG_SUPERVISION_PATTERN] processed=" << core.processed()
                  << " faults=" << core.faults() << "\n";
        return 0;
    }
    ```

=== "Example: Heartbeat"
    ```cpp
    /**
     * Watchdog Supervision Pattern example: Heartbeat.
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

        std::cout << "Watchdog Supervision Pattern | Heartbeat | total=" << total
                  << " | module=WatchdogSupervisor\n";
        return 0;
    }
    ```

=== "Example: Safety Loop"
    ```cpp
    /**
     * Watchdog Supervision Pattern example: Safety Loop.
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

        std::cout << "Watchdog Supervision Pattern | Safety Loop | total=" << total
                  << " | module=WatchdogSupervisor\n";
        return 0;
    }
    ```

=== "Example: Task Monitor"
    ```cpp
    /**
     * Watchdog Supervision Pattern example: Task Monitor.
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

        std::cout << "Watchdog Supervision Pattern | Task Monitor | total=" << total
                  << " | module=WatchdogSupervisor\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Watchdog Supervision Pattern example: 1.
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

        std::cout << "Watchdog Supervision Pattern | 1 | total=" << total
                  << " | module=WatchdogSupervisor\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Watchdog Supervision Pattern example: 2.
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

        std::cout << "Watchdog Supervision Pattern | 2 | total=" << total
                  << " | module=WatchdogSupervisor\n";
        return 0;
    }
    ```

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **Kicking unconditionally**: if the watchdog is kicked in the FreeRTOS idle hook or in a periodic timer ISR regardless of application state, a hung task is never detected — the watchdog is kicked even while the application is stuck in an infinite loop in another task. The kick must be conditional on all supervised tasks having completed their expected work.
    - **Single kick point for multi-task system**: with a single kick point, if any one task hangs but others continue running (including the task that kicks the watchdog), the hang is not detected. Implement logical watchdog channels — each task has its own flag; the master watchdog task only kicks the hardware WDT after verifying all flags are set.
    - **Kick timeout too long**: a 10-second watchdog timeout means a runaway actuator (motor, valve, pump) can operate uncontrolled for 10 seconds after a software fault. Choose the timeout based on the maximum tolerable fault duration, not on convenience.

!!! danger "Safety Risk"
    In ISO 26262 ASIL-C, a windowed watchdog is required — the watchdog must be kicked within a defined time window (e.g., between 50 ms and 100 ms after the last kick). Kicking too early (< 50 ms) or too late (> 100 ms) both trigger a reset. This detects both stuck code (early kick is impossible if code is stuck) and runaway code (early kick indicates the loop is too fast, suggesting data corruption). A simple non-windowed watchdog does not satisfy this requirement for ASIL-C.

## :material-flask: Test Plan

## Overview
Implements the Watchdog Supervision Pattern baseline via the `WatchdogSupervisor` class, which tracks serviced (processed) and missed (faults) watchdog kicks, returning a net supervision score, with a guard against pre-initialization use.

## Unit Under Test
- **File:** `watchdog.cpp`
- **Pattern:** Watchdog Supervision Pattern
- **Key Types/Functions:** `WatchdogSupervisor`, `WatchdogSupervisor::initialize`, `WatchdogSupervisor::step`, `WatchdogSupervisor::processed`, `WatchdogSupervisor::faults`

## Test Cases

### TC-01: initialize() activates the supervisor
- **Given:** Default-constructed `WatchdogSupervisor`
- **When:** `initialize()` called
- **Then:** Returns `true`

### TC-02: Tick event represents a successful watchdog kick
- **Given:** Initialized `WatchdogSupervisor`
- **When:** `step("tick")` called once
- **Then:** `processed() == 1`, `faults() == 0`

### TC-03: Fault event models a missed watchdog service
- **Given:** Initialized `WatchdogSupervisor`
- **When:** `step("fault")` called once
- **Then:** `faults() == 1`, `processed() == 0`

### TC-04: Canonical mixed sequence produces correct watchdog health
- **Given:** Initialized `WatchdogSupervisor`
- **When:** `{"tick", "tick", "fault", "tick"}` processed
- **Then:** `processed() == 3`, `faults() == 1`, net `== 2`

### TC-05: step before initialize returns -1
- **Given:** Uninitialized `WatchdogSupervisor`
- **When:** `step("tick")` called
- **Then:** Returns `-1`; counters remain `0`

### TC-06: Unknown event is ignored
- **Given:** Initialized `WatchdogSupervisor`
- **When:** `step("timeout")` called
- **Then:** Both counters remain `0`, returns `0`

## Edge Cases
- Real watchdogs trigger a system reset if not serviced within a window; the baseline only counts misses
- Multiple faults in succession indicate a hung or crashed task; net score goes negative
- `initialize()` twice must be idempotent

## Expected Outputs / Assertions
- After canonical sequence: `processed() == 3`, `faults() == 1`
- Console output: `[WATCHDOG_SUPERVISION_PATTERN] processed=3 faults=1`
- Uninitialized `step` returns `-1`

## :material-help-circle: Flashcards

???+ question "What is the Watchdog Supervision pattern and why is it important in embedded systems?"
    A watchdog timer requires the application to prove it is alive by periodically clearing (kicking) a hardware countdown timer. If the software hangs, the timer expires and forces a hardware reset. This provides autonomous recovery from software faults without external intervention — a key requirement in autonomous systems, unattended deployments, and functional safety standards (ISO 26262, IEC 62304, EN 50128).

???+ question "What are the real-time / memory constraints addressed by Watchdog Supervision?"
    The watchdog kick must occur within a fixed time window. The timeout must be shorter than the maximum tolerable fault duration (e.g., for a pump, the maximum time it can run uncontrolled). Memory: the watchdog peripheral is hardware — zero software memory. Logical watchdog channels (per-task flags) require one flag per supervised task — negligible RAM. The kick operation is a single hardware register write — O(1) with zero latency.

???+ question "How is Watchdog Supervision implemented in an RTOS environment?"
    Implement logical channels: each RTOS task has a `std::atomic<bool> alive_flag`. Each task sets its flag at the end of each successful iteration. A dedicated `WatchdogTask` (highest priority, 10 ms period) checks all flags, clears them, and kicks the hardware IWDG register only if all flags were set. If any flag was not set, a task missed its deadline — the watchdog task does not kick and the hardware WDT resets the system after its timeout expires.

???+ question "What safety considerations apply to Watchdog Supervision?"
    (1) Windowed watchdog: for ASIL-C/D use a windowed WDT that requires kicking within a specific time range (not too early, not too late). (2) Never kick in an ISR or idle hook unconditionally. (3) The watchdog reset reason must be logged to non-volatile memory (EEPROM/Flash) so the bootloader can report it as a fault condition. (4) After a watchdog reset, the system must enter a defined startup state — not silently resume from where it left off, which could replay the fault.

## :material-clipboard-check: Self Test

=== "Question 1"
    Your system has 4 RTOS tasks: ControlTask (5 ms period), SensorTask (10 ms period), CommTask (1 ms period), DiagTask (100 ms period). The IWDG timeout is 200 ms. Design a logical watchdog channel system and specify the master WDT kick period.

=== "Answer 1"
    Create 4 atomic alive flags, one per task. Each task sets its flag at the end of each healthy iteration. The WatchdogTask runs every 50 ms (5x the fastest task period, 4x safety margin before 200 ms timeout). It checks: ControlTask flag set at least once in 50 ms (≥10 iterations expected), SensorTask at least 5 times, CommTask at least 50 times, DiagTask may not have run in 50 ms (100 ms period) — so the DiagTask uses a 100 ms timeout channel and the master kick checks it every 100 ms. Only kick the IWDG if all expected flags are set. Clear all flags after checking.

=== "Question 2"
    After deploying to production, the system resets unexpectedly every 3–4 hours. The reset reason register shows IWDG reset. No core dumps are available. How do you diagnose which task caused the watchdog to fire?

=== "Answer 2"
    Add a non-volatile watchdog fault log: before the master task kicks the IWDG, log the current state of all alive flags to EEPROM or Flash (write-through, not buffered). When a reset occurs, the last log entry shows which flags were not set. On the next boot, the bootloader reads the log, sets a fault code, and reports it via UDS DTC. This gives a post-mortem trace of which task missed its deadline before the reset — without needing a JTAG debugger in the field.

## :material-check-circle: Summary

- Watchdog supervision provides autonomous recovery from software hangs by requiring periodic proof-of-life kicks.
- Use logical watchdog channels (one per task) so a single hung task triggers a reset even if other tasks are healthy.
- The kick must be conditional on verified healthy application state — never kick unconditionally.
- **Embedded tip:** On STM32, use the IWDG (Independent Watchdog) clocked from the 32 kHz LSI oscillator rather than the WWDG (Window Watchdog) clocked from APB1 — the IWDG continues running even if the main oscillator fails, providing protection against clock failures that a WWDG cannot detect.
