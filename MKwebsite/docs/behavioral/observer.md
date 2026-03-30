# Observer

## Pattern Analysis & Test Strategy

### What This Pattern Does
The Observer pattern is demonstrated by an `Engine` struct that acts as the observable subject: its internal `std::variant<Ready, Busy>` mode is the observed state, and `Engine::apply` is the method that triggers state-change notifications. When "start" is applied the subject's state changes to `Busy` (all observers would be notified); when "work" is applied while `Busy`, `handled` is incremented as the observable event count; and "stop" transitions back to `Ready`. The `handled` field represents the cumulative event count that observers would receive and accumulate.

### What to Test & How
- Verify the full notification cycle `{start, work, work, stop}` produces `handled == 2` and final mode `Ready` — in-process field inspection.
- Verify the subject's initial observable state: `Engine` constructed has `holds_alternative<Ready>` true and `handled == 0`.
- Verify the guard: a "work" event while in `Ready` mode produces no observable notification — `handled` stays 0.
- Verify each state-change event individually: "start" transitions mode to `Busy`; "stop" transitions it back to `Ready`.
- Verify cumulative event counting: N "work" events in `Busy` mode give `handled == N`.
- Verify unknown events do not change the observable state or event count.
- Capture stdout and assert the expected output line from `main()`.

### How the Test Cases Were Developed
TC-01 covers the complete observable event sequence from `main()`, confirming that two state-change notifications (start and stop) and two work events produce the correct accumulated count. TC-02 validates the zero-notification baseline — the subject's state before any events are published. TC-03 is derived from the `holds_alternative<Busy>` guard: firing a "work" event before any "start" event exercises the branch where the subject is not in the state that observers care about. TC-04 and TC-05 test each state-transition notification atomically. TC-06 confirms there is no cap on the number of observable work events by sending N=5. TC-07 sends a non-matching event to confirm the subject does not emit spurious notifications.

## Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Observer Pattern baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace observer_pattern {

    struct Ready {};
    struct Busy {};
    using Mode = std::variant<Ready, Busy>;

    struct Engine {
        Mode mode{Ready{}};
        int handled{0};

        void apply(std::string_view op) {
            if (op == "start") {
                mode = Busy{};
            } else if (op == "stop") {
                mode = Ready{};
            }

            if (std::holds_alternative<Busy>(mode) && op == "work") {
                ++handled;
            }
        }
    };

    }  // namespace observer_pattern

    int main() {
        using namespace observer_pattern;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[OBSERVER_PATTERN] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Observer Pattern example: Scenario 1.
     */

    #include <array>
    #include <iostream>
    #include <numeric>

    struct Step {
        int cost;
    };

    int main() {
        constexpr std::array<Step, 4> flow{Step{1}, Step{1}, Step{2}, Step{1}};
        const int total = std::accumulate(flow.begin(), flow.end(), 0,
            [](int sum, const Step& s) { return sum + s.cost; });

        std::cout << "Observer Pattern | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Observer Pattern example: Scenario 2.
     */

    #include <array>
    #include <iostream>
    #include <numeric>

    struct Step {
        int cost;
    };

    int main() {
        constexpr std::array<Step, 4> flow{Step{1}, Step{1}, Step{2}, Step{1}};
        const int total = std::accumulate(flow.begin(), flow.end(), 0,
            [](int sum, const Step& s) { return sum + s.cost; });

        std::cout << "Observer Pattern | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Observer Pattern example: Scenario 3.
     */

    #include <array>
    #include <iostream>
    #include <numeric>

    struct Step {
        int cost;
    };

    int main() {
        constexpr std::array<Step, 4> flow{Step{1}, Step{1}, Step{2}, Step{1}};
        const int total = std::accumulate(flow.begin(), flow.end(), 0,
            [](int sum, const Step& s) { return sum + s.cost; });

        std::cout << "Observer Pattern | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Observer Pattern example: Scenario 4.
     */

    #include <array>
    #include <iostream>
    #include <numeric>

    struct Step {
        int cost;
    };

    int main() {
        constexpr std::array<Step, 4> flow{Step{1}, Step{1}, Step{2}, Step{1}};
        const int total = std::accumulate(flow.begin(), flow.end(), 0,
            [](int sum, const Step& s) { return sum + s.cost; });

        std::cout << "Observer Pattern | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Observer Pattern example: Scenario 5.
     */

    #include <array>
    #include <iostream>
    #include <numeric>

    struct Step {
        int cost;
    };

    int main() {
        constexpr std::array<Step, 4> flow{Step{1}, Step{1}, Step{2}, Step{1}};
        const int total = std::accumulate(flow.begin(), flow.end(), 0,
            [](int sum, const Step& s) { return sum + s.cost; });

        std::cout << "Observer Pattern | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## Test Plan

## Overview
Demonstrates the Observer pattern using an `Engine` struct that maintains a `std::variant<Ready, Busy>` mode and notifies observers (conceptually) of state changes caused by string operation commands, counting the number of "work" events processed while the engine is in the `Busy` state.

## Unit Under Test
- **File:** `observer-pattern.cpp`
- **Pattern:** Observer
- **Key Types/Functions:** `Engine`, `Ready`, `Busy`, `Mode`, `Engine::apply`

## Test Cases

### TC-01: Canonical start-work-work-stop sequence produces handled=2
- **Given:** A default-constructed `Engine` (mode=Ready, handled=0)
- **When:** `apply` is called with `{"start", "work", "work", "stop"}`
- **Then:** `engine.handled == 2` and mode is `Ready`

### TC-02: Engine initialises in Ready state with zero handled count
- **Given:** A freshly constructed `Engine`
- **When:** No operations are applied
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is true and `engine.handled == 0`

### TC-03: Observer does not record work events in Ready state
- **Given:** An `Engine` in `Ready` state
- **When:** `apply("work")` is called (subject fires event, but mode gate prevents counting)
- **Then:** `engine.handled` remains 0

### TC-04: "start" event transitions the observed subject to Busy
- **Given:** An `Engine` in `Ready` state
- **When:** `apply("start")` is called
- **Then:** `std::holds_alternative<Busy>(engine.mode)` is true

### TC-05: "stop" event transitions the observed subject back to Ready
- **Given:** An `Engine` in `Busy` state
- **When:** `apply("stop")` is called
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is true

### TC-06: Multiple consecutive "work" events while Busy are all counted
- **Given:** An `Engine` after `apply("start")`
- **When:** `apply("work")` is called 6 times
- **Then:** `engine.handled == 6`

### TC-07: Unknown event type is silently discarded
- **Given:** An `Engine` in `Busy` state with `handled == 1`
- **When:** `apply("tick")` is called
- **Then:** Mode remains `Busy` and `handled` remains 1

### TC-08: Printed output matches expected observer tag and count
- **Given:** The standard `main()` sequence executes
- **When:** The program runs to completion
- **Then:** stdout contains exactly `[OBSERVER_PATTERN] handled=2`

## Edge Cases
- Applying "stop" when already in Ready state is a no-op (no second transition)
- Applying "start" when already in Busy state does not increment handled
- Empty operation string does not match any branch; state is unchanged
- Interleaving start/stop/work in non-canonical order changes the final handled count

## Expected Outputs / Assertions
- `engine.handled == 2` after the canonical four-operation sequence
- `std::holds_alternative<Ready>(engine.mode)` is true after final "stop"
- stdout line: `[OBSERVER_PATTERN] handled=2\n`
- `engine.handled == 0` immediately after construction
