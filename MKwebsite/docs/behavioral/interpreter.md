# Interpreter

## Pattern Analysis & Test Strategy

### What This Pattern Does
The Interpreter pattern is demonstrated by an `Engine` struct whose `apply` method interprets each string token against a small grammar: "start" is the terminal expression that switches `Engine::mode` from `Ready` to `Busy`; "work" is a non-terminal expression that fires only when the current mode is `Busy` and increments `Engine::handled`; and "stop" is the terminal expression that resets mode to `Ready`. The variant `std::variant<Ready, Busy>` holds the interpreter's current context, and the counter `handled` accumulates the semantic result of interpreting the token sequence.

### What to Test & How
- Verify the full token sequence `{start, work, work, stop}` is correctly interpreted as `handled == 2` with final mode `Ready` — in-process field inspection after sequential `apply` calls.
- Verify the initial interpreter context: a freshly constructed `Engine` has `holds_alternative<Ready>` true and `handled == 0`.
- Verify that the "work" terminal expression is context-sensitive: it is a no-op when interpreted in `Ready` context — inspect `handled` unchanged after `apply("work")` without prior "start".
- Verify each terminal expression in isolation: "start" produces `Busy` context; "stop" restores `Ready` context.
- Verify repeated "work" interpretation accumulates in `handled`: N interpretations in `Busy` context give `handled == N`.
- Verify unknown tokens are silently skipped by the interpreter — mode and `handled` unchanged.
- Capture stdout and assert the exact line printed by `main()`.

### How the Test Cases Were Developed
TC-01 replicates the sequence in `main()` as the primary regression, covering all three token types in correct order. TC-02 captures the zero-token baseline (no interpretation has occurred). TC-03 isolates the context-sensitive guard by feeding "work" with no preceding "start", mapping directly to the false branch of `holds_alternative<Busy>`. TC-04 and TC-05 verify each terminal expression individually so a single broken transition is detectable without the other masking it. TC-06 stress-tests the accumulation step by increasing N beyond 2 to confirm there is no early-exit logic. TC-07 confirms the interpreter's handling of tokens outside its defined grammar.

## Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Interpreter Pattern baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace interpreter_pattern {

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

    }  // namespace interpreter_pattern

    int main() {
        using namespace interpreter_pattern;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[INTERPRETER_PATTERN] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Interpreter Pattern example: Scenario 1.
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

        std::cout << "Interpreter Pattern | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Interpreter Pattern example: Scenario 2.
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

        std::cout << "Interpreter Pattern | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Interpreter Pattern example: Scenario 3.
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

        std::cout << "Interpreter Pattern | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Interpreter Pattern example: Scenario 4.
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

        std::cout << "Interpreter Pattern | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Interpreter Pattern example: Scenario 5.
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

        std::cout << "Interpreter Pattern | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## Test Plan

## Overview
Demonstrates the Interpreter pattern using an `Engine` struct that interprets string-based operation tokens, transitioning between `Ready` and `Busy` states via a `std::variant` and counting the number of "work" tokens processed while in the `Busy` state.

## Unit Under Test
- **File:** `interpreter-pattern.cpp`
- **Pattern:** Interpreter
- **Key Types/Functions:** `Engine`, `Ready`, `Busy`, `Mode`, `Engine::apply`

## Test Cases

### TC-01: Canonical start-work-work-stop sequence produces handled=2
- **Given:** A default-constructed `Engine` (mode=Ready, handled=0)
- **When:** `apply` is called with `{"start", "work", "work", "stop"}`
- **Then:** `engine.handled == 2` and mode is `Ready`

### TC-02: Engine starts in Ready state with handled=0
- **Given:** A freshly constructed `Engine`
- **When:** No operations are applied
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is true and `engine.handled == 0`

### TC-03: "work" token is not interpreted while in Ready state
- **Given:** An `Engine` in `Ready` state
- **When:** `apply("work")` is called
- **Then:** `engine.handled` stays 0 because the mode guard fails

### TC-04: "start" token is interpreted as a state transition to Busy
- **Given:** An `Engine` in `Ready` state
- **When:** `apply("start")` is called
- **Then:** `std::holds_alternative<Busy>(engine.mode)` is true

### TC-05: "stop" token is interpreted as a state transition back to Ready
- **Given:** An `Engine` in `Busy` state
- **When:** `apply("stop")` is called
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is true

### TC-06: Repeated "work" tokens while Busy accumulate handled count
- **Given:** An `Engine` after `apply("start")`
- **When:** `apply("work")` is called 3 times
- **Then:** `engine.handled == 3`

### TC-07: Unrecognised token is silently discarded
- **Given:** An `Engine` in `Busy` state with `handled == 1`
- **When:** `apply("noop")` is called
- **Then:** Mode remains `Busy` and `handled` remains 1

### TC-08: Printed output matches expected interpreter tag and count
- **Given:** The standard `main()` sequence executes
- **When:** The program runs to completion
- **Then:** stdout contains exactly `[INTERPRETER_PATTERN] handled=2`

## Edge Cases
- Issuing "start" when already Busy does not increment handled (start is not a work token)
- Issuing "stop" when already Ready is a no-op (no transition, no count change)
- An empty string `""` does not match any token and is silently discarded
- Sending "work" after "stop" does not increment handled because mode is Ready

## Expected Outputs / Assertions
- `engine.handled == 2` after the canonical four-operation sequence
- `std::holds_alternative<Ready>(engine.mode)` is true after final "stop"
- stdout line: `[INTERPRETER_PATTERN] handled=2\n`
- `engine.handled == 0` immediately after construction
