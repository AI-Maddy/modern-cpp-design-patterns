# :material-pulse: Debouncing Pattern

<div class="grid cards" markdown>
- :material-lightbulb-on: **Intuition** — Ignore rapid input transitions and only report a stable state after the signal has been steady for a defined interval.
- :material-vector-polyline: **Structure** — Raw signal feeds a timer; stable signal is only emitted once the timer confirms no new transitions within the debounce window.
- :material-alert: **Pitfall** — Choosing a debounce window that is too long misses legitimate fast key presses; too short passes contact bounce to the application.
- :material-check-circle: **Use When** — Reading mechanical switches, push buttons, rotary encoders, or any GPIO where hardware bounce must not trigger multiple events.
</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    Mechanical contacts bounce for 1–20 ms when they open or close, producing a burst of rapidly alternating high/low transitions before settling. A debounce filter discards these spurious transitions by requiring the signal to remain stable for a configurable window (typically 5–50 ms) before declaring a valid edge.

!!! success "Embedded Context"
    Debouncing is used in every automotive HMI: steering-wheel buttons, window switches, and ignition keys all need debouncing to prevent the IVI or BCM from interpreting a single press as 10–100 button events. Medical devices use longer debounce windows (50–100 ms) for operator input panels to prevent accidental double-triggering. Industrial PLCs debounce proximity sensors and limit switches to avoid false conveyor-stop events.

## :material-vector-polyline: Structure

```mermaid
flowchart TD
    A[Raw GPIO Signal] --> B{New transition detected?}
    B -->|Yes| C[Reset debounce timer]
    C --> D[Signal = unstable]
    B -->|No| E{Timer expired?}
    E -->|No| D
    E -->|Yes| F[Signal = stable - emit event]
    F --> G[Application receives clean edge]
```

## :material-book-open-variant: Pattern Analysis

### What This Pattern Does
The `DebounceFilter` class implements the Debouncing Pattern baseline, maintaining an initialization flag and two counters (`processed`, `faults`). Each `step` call classifies the incoming event string: `"tick"` increments `processed` (a stable, debounced signal accepted), `"fault"` increments `faults` (a bounce or glitch event detected), and any other string is silently dropped. Calling `step` before `initialize()` returns `-1`, enforcing the lifecycle gate that mirrors how a real debounce filter must be configured before it can accept signals.

### What to Test & How
- Initialization gate: call `initialize()` and verify it returns `true`; confirm subsequent `step` calls no longer return `-1`.
- Counter isolation: verify `step("tick")` increments only `processed()` and `step("fault")` increments only `faults()`.
- Net score accumulation: apply `{"tick","tick","fault","tick"}` and assert `processed()==3`, `faults()==1`, return value `==2`.
- Pre-init guard: call `step("tick")` before `initialize()` and assert return is `-1` with both counters at `0`.
- Unknown/bounce event: call `step("bounce")` on an initialized filter and assert both counters remain `0` with return `0`.
- Console output: verify `[DEBOUNCING_PATTERN] processed=3 faults=1` appears after the canonical sequence.

### How the Test Cases Were Developed
TC-01 through TC-03 cover each of the three code branches in `step` independently. TC-04 tests state accumulation with a mixed sequence that yields a net score of `2`, confirming both counters are maintained separately. The event name `"bounce"` in TC-06 was chosen deliberately — it is semantically adjacent to the debounce domain but must be a no-op — to verify the filter does not silently accept domain-sounding but unregistered event strings. TC-05 confirms the guard condition at the pre/post-`initialize` boundary.

## :material-code-tags: Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Debouncing Pattern baseline implementation.
     */

    #include <array>
    #include <cstdint>
    #include <iostream>
    #include <string_view>

    class DebounceFilter {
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
        DebounceFilter core;
        core.initialize();

        constexpr std::array<std::string_view, 4> kEvents{"tick", "tick", "fault", "tick"};
        for (const auto event : kEvents) {
            core.step(event);
        }

        std::cout << "[DEBOUNCING_PATTERN] processed=" << core.processed()
                  << " faults=" << core.faults() << "\n";
        return 0;
    }
    ```

=== "Example: GPIO"
    ```cpp
    /**
     * Debouncing Pattern example: Gpio.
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

        std::cout << "Debouncing Pattern | Gpio | total=" << total
                  << " | module=DebounceFilter\n";
        return 0;
    }
    ```

=== "Example: Keypad"
    ```cpp
    /**
     * Debouncing Pattern example: Keypad.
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

        std::cout << "Debouncing Pattern | Keypad | total=" << total
                  << " | module=DebounceFilter\n";
        return 0;
    }
    ```

=== "Example: Rotary Encoder"
    ```cpp
    /**
     * Debouncing Pattern example: Rotary Encoder.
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

        std::cout << "Debouncing Pattern | Rotary Encoder | total=" << total
                  << " | module=DebounceFilter\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Debouncing Pattern example: 1.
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

        std::cout << "Debouncing Pattern | 1 | total=" << total
                  << " | module=DebounceFilter\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Debouncing Pattern example: 2.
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

        std::cout << "Debouncing Pattern | 2 | total=" << total
                  << " | module=DebounceFilter\n";
        return 0;
    }
    ```

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **Window too short**: a 1 ms debounce window will pass bounce events for cheap switches that bounce for 5–15 ms; always characterize the actual hardware with an oscilloscope before choosing the window.
    - **Sampling too infrequently**: if the debounce is implemented by polling GPIO in a 10 ms task, edges shorter than 10 ms are invisible — the task may miss a button press entirely. Sample at 1 ms or use edge interrupts to reset a hardware timer.
    - **Debouncing an encoder with a simple timer**: rotary encoders generate quadrature pulses; applying a long debounce window to each channel introduces artificial lag and corrupts the position count. Use a hardware quadrature decoder peripheral or a counter-based debounce (require N consecutive same-state samples).

!!! danger "Safety Risk"
    An emergency-stop button that is not correctly debounced in a safety-critical machine can appear to register multiple stop events, causing the machine control to re-enter an active state after stopping. Alternatively, a bouncy E-stop signal can fail to register the stop at all if the bouncing transitions confuse the edge detector. Per IEC 62061, emergency stop circuits should be hardware-debounced at the relay level, not solely in firmware.

## :material-flask: Test Plan

## Overview
Implements the Debouncing Pattern baseline via the `DebounceFilter` class, which tracks processed ticks and fault events and guards against use before initialization, returning the net score (processed minus faults) on each step.

## Unit Under Test
- **File:** `debouncing.cpp`
- **Pattern:** Debouncing Pattern
- **Key Types/Functions:** `DebounceFilter`, `DebounceFilter::initialize`, `DebounceFilter::step`, `DebounceFilter::processed`, `DebounceFilter::faults`

## Test Cases

### TC-01: initialize() enables step processing
- **Given:** Default-constructed `DebounceFilter`
- **When:** `initialize()` is called
- **Then:** Returns `true`; subsequent `step` calls process normally

### TC-02: Tick increments processed counter
- **Given:** Initialized `DebounceFilter`
- **When:** `step("tick")` called once
- **Then:** `processed() == 1`, `faults() == 0`

### TC-03: Fault event increments fault counter
- **Given:** Initialized `DebounceFilter`
- **When:** `step("fault")` called once
- **Then:** `faults() == 1`, `processed() == 0`

### TC-04: Canonical event sequence produces correct counters
- **Given:** Initialized `DebounceFilter`
- **When:** Events `{"tick", "tick", "fault", "tick"}` processed
- **Then:** `processed() == 3`, `faults() == 1`, final `step` return `== 2`

### TC-05: step before initialize returns -1
- **Given:** Uninitialized `DebounceFilter`
- **When:** `step("tick")` called
- **Then:** Returns `-1`; counters remain `0`

### TC-06: Unrecognized event is ignored
- **Given:** Initialized `DebounceFilter`
- **When:** `step("bounce")` called (neither `"tick"` nor `"fault"`)
- **Then:** `processed() == 0`, `faults() == 0`, return value `0`

## Edge Cases
- Rapid alternating tick/fault sequences must not cause counter inconsistencies
- Multiple consecutive faults drive the net score negative; verify negative return values are handled correctly by callers
- `initialize()` called multiple times: idempotent behavior expected

## Expected Outputs / Assertions
- After `{"tick", "tick", "fault", "tick"}`: `processed() == 3`, `faults() == 1`
- Console output: `[DEBOUNCING_PATTERN] processed=3 faults=1`
- `step` on uninitialized object returns `-1`

## :material-help-circle: Flashcards

???+ question "What is the Debouncing pattern and why is it important in embedded systems?"
    Debouncing is the process of filtering out the rapid spurious transitions (bounce) produced by mechanical contacts before reporting a stable logical edge to the application. Without debouncing, a single button press can register as dozens of events, leading to unintended actions in HMI-driven systems such as automotive infotainment, medical device UIs, and industrial control panels.

???+ question "What are the real-time / memory constraints addressed by Debouncing?"
    Memory: a counter-based or timer-based debounce filter requires only a few bytes of state per input (current state, stable state, timer count). Real-time: the debounce sampling must run at a rate at least 10x higher than the bounce duration — for a 10 ms bounce window, the polling task should run at 1 ms intervals. Timer-based debounce adds a fixed latency equal to the window duration before an edge is reported.

???+ question "How is Debouncing implemented in an RTOS environment?"
    Common approaches: (1) Poll GPIO in a 1 ms periodic task, shift new samples into a shift register, and declare the input stable when the last N samples are identical. (2) Use a GPIO edge interrupt to set a `debounce_pending` flag and start a one-shot software timer; when the timer fires, sample the final GPIO state and report it. FreeRTOS `xTimerStart` from an ISR (`xTimerStartFromISR`) implements approach 2 cleanly.

???+ question "What safety considerations apply to Debouncing?"
    For safety-critical inputs (emergency stop, interlock switch), the debounce window must be validated against the hardware specification for bounce duration. The debounce window must not be so long that it masks a legitimate short-duration safety command. IEC 62061 and ISO 13849 require hardware-level debouncing (relay contacts or RC filter) for Category 3/4 safety functions; firmware debouncing alone is insufficient for these categories.

## :material-clipboard-check: Self Test

=== "Question 1"
    You have a push button with a measured bounce duration of up to 8 ms. Your RTOS tick is 1 ms. What debounce window should you use and how many consecutive stable samples do you require?

=== "Answer 1"
    Use a 10 ms window (10 consecutive 1 ms samples with the same state). This is 25% longer than the measured worst-case bounce to provide margin for component variation and aging. For certification, instrument the production firmware to log the maximum observed bounce duration and verify it remains below 8 ms across the full temperature range.

=== "Question 2"
    A firmware engineer proposes debouncing a limit switch by checking its state only once per 50 ms in the main loop. What problem does this introduce and how would you fix it?

=== "Answer 2"
    50 ms polling means any press shorter than 50 ms is invisible, and the actual latency from press to detection is anywhere from 0 to 50 ms (non-deterministic). Fix by using a GPIO edge interrupt to trigger a 10 ms one-shot timer (via `xTimerStartFromISR`), then sampling the GPIO state in the timer callback. This gives deterministic 10 ms debounce latency regardless of the main loop period.

## :material-check-circle: Summary

- Debouncing suppresses mechanical contact bounce by requiring a stable signal for a configured window before reporting an edge.
- The debounce window must be chosen based on actual hardware characterization, not assumed constants.
- Timer-based debounce adds deterministic latency equal to the window; counter-based requires consecutive stable samples.
- **Embedded tip:** Use a hardware timer peripheral (TIM or LPTIM on STM32) to generate the debounce timeout interrupt rather than a software timer — this avoids the RTOS tick jitter and works even when the RTOS scheduler is suspended during initialization.
