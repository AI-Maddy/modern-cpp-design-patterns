# State

## Pattern Analysis & Test Strategy

### What This Pattern Does
The State pattern is demonstrated most directly here: the `Engine` struct has two concrete state classes, `Ready` and `Busy`, held as alternatives in a `std::variant<Ready, Busy>`. The `Engine::apply` method changes the engine's behaviour based on the current active state — in `Ready`, "start" causes a transition to `Busy` and "work" is ignored; in `Busy`, "work" increments `handled` and "stop" transitions back to `Ready`. The pattern ensures the engine's response to a given string depends entirely on which state object is currently active.

### What to Test & How
- Verify that the state-dependent response to the full sequence `{start, work, work, stop}` is `handled == 2` with final state `Ready` — in-process field inspection.
- Verify the `Ready` state is active at construction and that `handled == 0`.
- Verify that "work" in `Ready` state is ignored (state-specific behaviour: Ready does not process work) — `handled` unchanged.
- Verify the `Ready`→`Busy` transition triggered by "start" in isolation — inspect `holds_alternative<Busy>`.
- Verify the `Busy`→`Ready` transition triggered by "stop" in isolation — inspect `holds_alternative<Ready>`.
- Verify that "work" in `Busy` state accumulates `handled` without limit — test N=5.
- Verify unrecognised strings leave the active state and `handled` unchanged.
- Capture stdout and assert the expected line from `main()`.

### How the Test Cases Were Developed
TC-01 exercises the full state-machine cycle from `main()`, covering every state transition and the state-specific "work" response. TC-02 establishes the initial active-state invariant (Ready, handled=0). TC-03 directly targets the `Ready` state's handling of "work" — the key state-pattern behaviour that distinguishes it from Command or Chain of Responsibility is that the state object itself dictates whether "work" has any effect. TC-04 and TC-05 isolate the two transitions so each can be verified atomically. TC-06 stresses the `Busy` state's "work" response to confirm unbounded accumulation. TC-07 confirms neither state has a side-effect for unrecognised inputs.

## Implementation

=== "Main Implementation"
    ```cpp
    /**
     * State Pattern baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace state_pattern {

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

    }  // namespace state_pattern

    int main() {
        using namespace state_pattern;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[STATE_PATTERN] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * State Pattern example: Scenario 1.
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

        std::cout << "State Pattern | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * State Pattern example: Scenario 2.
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

        std::cout << "State Pattern | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * State Pattern example: Scenario 3.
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

        std::cout << "State Pattern | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * State Pattern example: Scenario 4.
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

        std::cout << "State Pattern | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * State Pattern example: Scenario 5.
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

        std::cout << "State Pattern | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## Test Plan

## Overview
Demonstrates the State pattern using an `Engine` struct whose behaviour changes based on its internal `std::variant<Ready, Busy>` state, responding to string operation commands by transitioning states and counting "work" events only when in the `Busy` state.

## Unit Under Test
- **File:** `state-pattern.cpp`
- **Pattern:** State
- **Key Types/Functions:** `Engine`, `Ready`, `Busy`, `Mode`, `Engine::apply`

## Test Cases

### TC-01: Canonical start-work-work-stop sequence produces handled=2
- **Given:** A default-constructed `Engine` (mode=Ready, handled=0)
- **When:** `apply` is called with `{"start", "work", "work", "stop"}`
- **Then:** `engine.handled == 2` and mode is `Ready`

### TC-02: Default state is Ready, handled=0
- **Given:** A freshly constructed `Engine`
- **When:** State fields are read
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is true and `engine.handled == 0`

### TC-03: In Ready state, "work" is not processed (state-dependent behaviour)
- **Given:** An `Engine` in `Ready` state
- **When:** `apply("work")` is called
- **Then:** `engine.handled` stays 0

### TC-04: Applying "start" causes transition to Busy state
- **Given:** An `Engine` in `Ready` state
- **When:** `apply("start")` is called
- **Then:** The state transitions to `Busy`; `std::holds_alternative<Busy>(engine.mode)` is true

### TC-05: Applying "stop" causes transition from Busy back to Ready state
- **Given:** An `Engine` in `Busy` state
- **When:** `apply("stop")` is called
- **Then:** The state transitions to `Ready`; `std::holds_alternative<Ready>(engine.mode)` is true

### TC-06: In Busy state, each "work" increments handled by 1
- **Given:** An `Engine` in `Busy` state
- **When:** `apply("work")` is called N times
- **Then:** `engine.handled == N`

### TC-07: Unrecognised operation does not trigger any state transition
- **Given:** An `Engine` in `Busy` state with `handled == 2`
- **When:** `apply("freeze")` is called
- **Then:** Mode remains `Busy` and `handled` remains 2

### TC-08: Printed output matches expected state-pattern tag and count
- **Given:** The standard `main()` sequence executes
- **When:** The program runs to completion
- **Then:** stdout contains exactly `[STATE_PATTERN] handled=2`

## Edge Cases
- Transitioning from Ready to Busy and back without any "work" ops leaves handled=0
- Calling "start" when already in Busy state does not affect handled (start is not work)
- Calling "stop" when already in Ready state is a no-op (no transition, no count change)
- Empty string `""` passed to apply does not match any branch; state is unchanged

## Expected Outputs / Assertions
- `engine.handled == 2` after the canonical four-operation sequence
- `std::holds_alternative<Ready>(engine.mode)` is true after final "stop"
- stdout line: `[STATE_PATTERN] handled=2\n`
- `engine.handled == 0` immediately after construction
