# Command

## Pattern Analysis & Test Strategy

### What This Pattern Does
The Command pattern is demonstrated by an `Engine` struct where each string passed to `apply` represents a discrete command object: "start" and "stop" are mode-switching commands that change `Engine::mode` between `Ready` and `Busy`, and "work" is an execution command that increments `Engine::handled` only when the engine is in the `Busy` state. The commands are decoupled from the receiver's internal logic — the caller simply issues a string command without knowing how the engine processes it.

### What to Test & How
- Verify the canonical command sequence `{start, work, work, stop}` leaves `handled == 2` and mode `Ready` — in-process field inspection after sequential `apply` calls.
- Verify the initial state: `Engine` constructed with no commands applied has `holds_alternative<Ready>` true and `handled == 0`.
- Verify the guard: dispatching the "work" command while in `Ready` state does not increment `handled` — the Busy-state guard condition must reject the command.
- Verify each mode-switching command individually: "start" transitions to `Busy`, "stop" transitions back to `Ready` — inspect `holds_alternative` after each single command.
- Verify counter accumulation: issuing N "work" commands while `Busy` gives `handled == N` — test with N=5.
- Verify unrecognised command strings are silently ignored — inspect mode and `handled` unchanged after `apply("pause")`.
- Capture stdout and assert the exact line `[COMMAND_PATTERN] handled=2`.

### How the Test Cases Were Developed
TC-01 is the canonical scenario from `main()`; it forms the primary regression for all four commands working together. TC-02 establishes the zero-argument construction invariant and acts as a baseline for all subsequent state assertions. TC-03 is derived from the `holds_alternative<Busy>` guard: the simplest command sequence that exercises the false branch is a single "work" command before any "start". TC-04 and TC-05 decompose the full sequence into atomic single-command checks so a regression in either transition is immediately localised. TC-06 tests accumulation beyond 2 to confirm the counter is unbounded. TC-07 targets the implicit no-match arm by supplying a command string ("pause") that exists in no branch of `apply`.

## Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Command Pattern baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace command_pattern {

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

    }  // namespace command_pattern

    int main() {
        using namespace command_pattern;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[COMMAND_PATTERN] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Command Pattern example: Scenario 1.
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

        std::cout << "Command Pattern | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Command Pattern example: Scenario 2.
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

        std::cout << "Command Pattern | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Command Pattern example: Scenario 3.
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

        std::cout << "Command Pattern | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Command Pattern example: Scenario 4.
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

        std::cout << "Command Pattern | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Command Pattern example: Scenario 5.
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

        std::cout << "Command Pattern | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## Test Plan

## Overview
Demonstrates the Command pattern using an `Engine` struct that holds a `std::variant<Ready, Busy>` mode and dispatches string-based operation commands, incrementing a `handled` counter only when a "work" command is issued while the engine is in the `Busy` state.

## Unit Under Test
- **File:** `command-pattern.cpp`
- **Pattern:** Command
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

### TC-03: "work" command without prior "start" does not count
- **Given:** An `Engine` in `Ready` state
- **When:** `apply("work")` is called
- **Then:** `engine.handled` remains 0

### TC-04: "start" command transitions mode to Busy
- **Given:** An `Engine` in `Ready` state
- **When:** `apply("start")` is called
- **Then:** `std::holds_alternative<Busy>(engine.mode)` is true

### TC-05: "stop" command transitions mode back to Ready
- **Given:** An `Engine` in `Busy` state
- **When:** `apply("stop")` is called
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is true

### TC-06: Multiple "work" commands accumulate in handled
- **Given:** An `Engine` after `apply("start")`
- **When:** `apply("work")` is called N times
- **Then:** `engine.handled == N`

### TC-07: Unrecognised command string has no effect on mode or handled
- **Given:** An `Engine` in `Busy` state with `handled == 1`
- **When:** `apply("pause")` is called
- **Then:** Mode remains `Busy` and `handled` remains 1

### TC-08: Printed output matches expected tag and count
- **Given:** The standard `main()` sequence executes
- **When:** The program runs to completion
- **Then:** stdout contains exactly `[COMMAND_PATTERN] handled=2`

## Edge Cases
- Double "start" without intervening "stop" leaves engine Busy (idempotent)
- "stop" on an already-Ready engine leaves it Ready (no-op)
- Empty string `""` passed to `apply` does not match any branch
- Alternating start/stop cycles reset and re-accumulate `handled` independently

## Expected Outputs / Assertions
- `engine.handled == 2` after the canonical four-operation sequence
- `std::holds_alternative<Ready>(engine.mode)` is true after final "stop"
- stdout line: `[COMMAND_PATTERN] handled=2\n`
- `engine.handled == 0` immediately after construction
