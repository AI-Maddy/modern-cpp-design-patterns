# :material-state-machine: State Machine Pattern

<div class="grid cards" markdown>
- :material-lightbulb-on: **Intuition** — Make all possible behaviors explicit by enumerating states and defining exactly which transitions are valid from each state.
- :material-vector-polyline: **Structure** — States with entry/exit/do actions; transitions guarded by conditions; events drive transitions between states.
- :material-alert: **Pitfall** — A missing transition (undefined behavior for an event in a state) causes undefined behavior; always handle every event in every state, even if only to log and ignore it.
- :material-check-circle: **Use When** — An object's behavior depends on its current mode/state; state transitions must be auditable, testable, and provably complete.
</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    A state machine models an object's lifecycle as a finite set of states where the object can reside at any time, and a set of transitions that move it from one state to another in response to events or conditions. Each state defines a specific behavior. Transitions are explicit and guarded by conditions. This makes the system's behavioral logic transparent, auditable, and testable — every possible scenario is either handled or provably not reachable.

!!! success "Embedded Context"
    State machines appear throughout embedded firmware: a UART driver has states (IDLE, TRANSMITTING, RECEIVING, ERROR); an automotive charging controller has states (DISCONNECTED, NEGOTIATING, CHARGING, FAULTED, COMPLETE); a medical infusion pump has states (PRIMING, RUNNING, PAUSED, OCCLUSION_ALARM, EMPTY_ALARM). In safety-critical applications (ISO 26262, IEC 62304), state machines are required because the standard demands that all modes of operation are explicitly defined and transitions between them are verified.

## :material-vector-polyline: Structure

```mermaid
stateDiagram-v2
    [*] --> Idle : system start
    Idle --> Initializing : init_cmd
    Initializing --> Ready : init_complete
    Initializing --> Faulted : init_fail
    Ready --> Running : start_cmd
    Running --> Ready : stop_cmd
    Running --> Faulted : fault_detected
    Faulted --> Idle : reset_cmd
    Running --> [*] : shutdown_cmd
```

## :material-book-open-variant: Pattern Analysis

### What This Pattern Does
The `StateEngine` class implements the State Machine Pattern baseline, tracking valid state transitions (`step("tick")` — incrementing `processed`) and invalid or rejected transitions (`step("fault")` — incrementing `faults`). The net score reflects the transition reliability of the state machine. The pre-initialization guard returning `-1` models the requirement that the state engine must be configured with initial state and transition table before any event can drive a transition.

### What to Test & How
- Engine activation: call `initialize()` and verify it returns `true`.
- Valid transition: `step("tick")` increments only `processed()`.
- Invalid/rejected transition: `step("fault")` increments only `faults()`.
- Accumulation: apply `{"tick","tick","fault","tick"}` and assert `processed()==3`, `faults()==1`, return `==2`.
- Pre-init guard: `step("tick")` before `initialize()` returns `-1` with counters at `0`.
- Unknown event: `step("reset")` leaves both counters at `0` and returns `0`.
- Console output: verify `[STATE_MACHINE_PATTERN] processed=3 faults=1`.

### How the Test Cases Were Developed
TC-01 through TC-03 cover each branch in `step`. TC-04 uses a mixed four-event sequence with net score `2` to confirm independent counter accumulation. The unknown event `"reset"` in TC-06 was chosen because state machine resets are a real concept; confirming it is silently dropped ensures the baseline does not accidentally handle state management events through the `step` interface. TC-05 tests the guard condition at the initialization boundary.

## :material-code-tags: Implementation

=== "Main Implementation"
    ```cpp
    /**
     * State Machine Pattern baseline implementation.
     */

    #include <array>
    #include <cstdint>
    #include <iostream>
    #include <string_view>

    class StateEngine {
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
        StateEngine core;
        core.initialize();

        constexpr std::array<std::string_view, 4> kEvents{"tick", "tick", "fault", "tick"};
        for (const auto event : kEvents) {
            core.step(event);
        }

        std::cout << "[STATE_MACHINE_PATTERN] processed=" << core.processed()
                  << " faults=" << core.faults() << "\n";
        return 0;
    }
    ```

=== "Example: Automotive"
    ```cpp
    /**
     * State Machine Pattern example: Automotive.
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

        std::cout << "State Machine Pattern | Automotive | total=" << total
                  << " | module=StateEngine\n";
        return 0;
    }
    ```

=== "Example: Fault Handling"
    ```cpp
    /**
     * State Machine Pattern example: Fault Handling.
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

        std::cout << "State Machine Pattern | Fault Handling | total=" << total
                  << " | module=StateEngine\n";
        return 0;
    }
    ```

=== "Example: Medical Device"
    ```cpp
    /**
     * State Machine Pattern example: Medical Device.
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

        std::cout << "State Machine Pattern | Medical Device | total=" << total
                  << " | module=StateEngine\n";
        return 0;
    }
    ```

=== "Example: RTOS"
    ```cpp
    /**
     * State Machine Pattern example: Rtos.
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

        std::cout << "State Machine Pattern | Rtos | total=" << total
                  << " | module=StateEngine\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * State Machine Pattern example: 1.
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

        std::cout << "State Machine Pattern | 1 | total=" << total
                  << " | module=StateEngine\n";
        return 0;
    }
    ```

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **Missing transitions (implicit undefined behavior)**: if a `FAULT` event arrives while the state machine is in the `IDLE` state and there is no transition defined for it, the behavior is undefined. In a `switch`/`case` implementation, the missing case falls through silently. Always add a default case that logs an unexpected event and stays in the current state.
    - **Re-entrant events during transition execution**: if a transition action calls code that generates another event before the first transition completes, and the state machine is not re-entrant, the second event is processed against the intermediate (half-updated) state. Use an event queue to serialize all events through the state machine.
    - **State explosion**: for a system with N independent boolean flags, a naive state machine has 2^N states. Decompose into parallel (orthogonal) state machines or use hierarchical state machines (HSMs) to manage complexity.

!!! danger "Safety Risk"
    In an ISO 26262 ASIL-B electric vehicle charge controller, if the state machine can transition directly from `CHARGING` to `DISCONNECTED` without passing through `STOP_CHARGING` (which disables the relay and de-energizes the connector), a user can touch a live connector. The state machine transition table must be formally verified (model checking with tools like UPPAAL or Spin) to prove that the live-connector state is unreachable without a prior relay-disable action.

## :material-flask: Test Plan

## Overview
Implements the State Machine Pattern baseline via the `StateEngine` class, which tracks processed state transitions (ticks) and fault events, returning a net score, with a guard against pre-initialization use.

## Unit Under Test
- **File:** `state-machine.cpp`
- **Pattern:** State Machine Pattern
- **Key Types/Functions:** `StateEngine`, `StateEngine::initialize`, `StateEngine::step`, `StateEngine::processed`, `StateEngine::faults`

## Test Cases

### TC-01: initialize() activates the state engine
- **Given:** Default-constructed `StateEngine`
- **When:** `initialize()` called
- **Then:** Returns `true`

### TC-02: Tick event models a valid state transition
- **Given:** Initialized `StateEngine`
- **When:** `step("tick")` called once
- **Then:** `processed() == 1`, `faults() == 0`

### TC-03: Fault event models an invalid or rejected transition
- **Given:** Initialized `StateEngine`
- **When:** `step("fault")` called once
- **Then:** `faults() == 1`, `processed() == 0`

### TC-04: Canonical mixed sequence yields correct state
- **Given:** Initialized `StateEngine`
- **When:** `{"tick", "tick", "fault", "tick"}` processed
- **Then:** `processed() == 3`, `faults() == 1`, net `== 2`

### TC-05: step before initialize returns -1
- **Given:** Uninitialized `StateEngine`
- **When:** `step("tick")` called
- **Then:** Returns `-1`; counters remain `0`

### TC-06: Unknown event is silently discarded
- **Given:** Initialized `StateEngine`
- **When:** `step("reset")` called
- **Then:** Both counters remain `0`, returns `0`

## Edge Cases
- State machines in real embedded systems maintain a current-state variable; the baseline omits state tracking and only counts transitions
- Re-entrant events during a transition handler must be queued; not modeled here
- `initialize()` twice must be idempotent

## Expected Outputs / Assertions
- After canonical sequence: `processed() == 3`, `faults() == 1`
- Console output: `[STATE_MACHINE_PATTERN] processed=3 faults=1`
- Uninitialized `step` returns `-1`

## :material-help-circle: Flashcards

???+ question "What is the State Machine pattern and why is it important in embedded systems?"
    A state machine models an object's lifecycle as a finite set of states with defined transitions. Every possible behavior is explicit — there are no implicit "if we're somewhere doing something" branches scattered through the code. In embedded systems, this is critical for control software, protocol stacks, and mode management because it makes all behavioral paths auditable, testable against a state diagram, and provably complete — required properties for functional safety certification.

???+ question "What are the real-time / memory constraints addressed by State Machine?"
    Memory: a flat state machine is implemented as an `enum` for state and a `switch`/`case` dispatch — zero heap, O(1) transition. A table-driven state machine uses a 2D array of function pointers (state × event) — O(1) transition, O(S × E) ROM for the table. Real-time: each `process_event()` call has bounded WCET determined by the longest transition action, making the state machine schedulable in hard real-time systems.

???+ question "How is State Machine implemented in an RTOS environment?"
    The state machine runs in an RTOS task that blocks on an event queue (`xQueueReceive`). When an event arrives, `process_event(state, event)` is called, which executes the transition action and updates the current state. Events from ISRs or other tasks are posted to the queue with `xQueueSendFromISR` or `xQueueSend`. This naturally serializes all event processing and prevents re-entrancy issues.

???+ question "What safety considerations apply to State Machine?"
    (1) Complete transition tables: every (state, event) pair must have a defined action — even if it is "log and ignore". Static analysis tools can detect missing transitions. (2) Entry to FAULTED state must be possible from every state — a fault event arriving in any state must result in a safe reaction. (3) For ASIL-B and above, the state machine should be formally verified (model checking) to prove safety properties (e.g., "the relay is never energized in the FAULTED state"). (4) State transitions must be atomic with respect to the RTOS scheduler — no two tasks should process events concurrently.

## :material-clipboard-check: Self Test

=== "Question 1"
    A charging state machine has states: DISCONNECTED, NEGOTIATING, CHARGING, FAULTED. Events: CONNECT, HANDSHAKE_OK, HANDSHAKE_FAIL, CHARGE_COMPLETE, FAULT, DISCONNECT, RESET. Draw the transition table and identify any missing transitions that could be dangerous.

=== "Answer 1"
    Critical missing transitions to check: (1) FAULT event in DISCONNECTED state — should stay in DISCONNECTED or go to FAULTED; (2) DISCONNECT event in CHARGING state — must pass through a STOP_CHARGING action before entering DISCONNECTED (never directly bypass the relay-disable step); (3) RESET event in all states — must be able to recover to DISCONNECTED from any state. Dangerous gap: if CHARGING→DISCONNECTED is allowed without relay-disable, the connector can remain live after disconnection.

=== "Question 2"
    Your state machine's `CHARGING` state has an entry action that starts a hardware timer. The `FAULTED` state has an exit action that stops the timer. Can the timer ever be left running after a fault? How do you verify this?

=== "Answer 2"
    Potential gap: if there is a direct transition from `CHARGING` to a new `EMERGENCY_STOP` state that bypasses `FAULTED`, the timer's exit action in `FAULTED` never runs and the timer continues running in `EMERGENCY_STOP`. Fix: use hierarchical state machine — put timer start/stop in the entry/exit of a parent `ACTIVE` state that contains both `CHARGING` and `EMERGENCY_STOP`; the parent exit action always stops the timer regardless of which child state was active. Verify with model checking: assert that "if state ≠ CHARGING, then timer is stopped" is always true.

## :material-check-circle: Summary

- State machines make all behavioral paths explicit and auditable, eliminating implicit "else" behavior scattered through the code.
- Every (state, event) pair must have a defined action — use a default "log and ignore" case to catch unexpected events.
- Use an RTOS event queue to serialize all event processing and prevent re-entrancy.
- **Embedded tip:** Implement the state machine as a table of function pointers indexed by `[current_state][event_id]`. The transition table is ROM-resident, takes zero RAM at runtime, and the compiler can detect missing entries with `-Wmissing-field-initializers`. This is more maintainable and verifiable than a nested `switch`/`case` as the state machine grows.
