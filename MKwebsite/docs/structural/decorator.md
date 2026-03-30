# Decorator

## Pattern Analysis & Test Strategy

### What This Pattern Does
The Decorator pattern here dynamically adds work-counting behavior to the `Engine` by transitioning it into the `Busy{}` state — the decorator layer. When `apply("start")` is called, the engine is "decorated" with the ability to count work units; `apply("stop")` removes that decoration, returning the engine to its base `Ready{}` behavior. The `std::variant<Ready, Busy>` mode is the mechanism: `Busy{}` wraps the base state and adds the counting responsibility, while `Ready{}` is the undecorated baseline.

### What to Test & How
- Verify that `apply("start")` applies the `Busy` decoration: `std::holds_alternative<Busy>(engine.mode) == true`.
- Verify that `apply("stop")` removes the decoration: `std::holds_alternative<Ready>(engine.mode) == true`.
- Verify that the decorated `Busy` state increments `handled` on each `"work"` call.
- Verify that the undecorated `Ready` state leaves `handled` unchanged on `"work"` — the counting behavior is absent without the decorator.
- Verify that repeated `"start"` does not stack decorators — a second `"start"` while already `Busy` must not multiply the effect of subsequent `"work"` calls.
- Verify that unknown commands pass through both the decorated and undecorated states without side effects.
- Verify multi-cycle decorate/undecorate accumulation correctness.
- Testing approach: in-process `Engine` calls with `std::holds_alternative` assertions; stdout capture to confirm `[DECORATOR_PATTERN] handled=2`.

### How the Test Cases Were Developed
TC-01 maps the canonical four-command sequence that demonstrates a single decorate/undecorate cycle with two work units. TC-02 verifies the core Decorator invariant: behavior is added by entering `Busy{}` and absent in `Ready{}`. TC-03 directly tests the state transitions that apply and remove the decoration. TC-04 checks that decoration is not stackable — a crucial property, since double-decorating would double the counting rate. TC-05 covers the unrecognized-command no-op across both decorated and undecorated states. TC-06 validates multi-cycle accumulation to confirm the decorator correctly accumulates across reapplication.

## Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Decorator Pattern baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace decorator_pattern {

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

    }  // namespace decorator_pattern

    int main() {
        using namespace decorator_pattern;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[DECORATOR_PATTERN] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Decorator Pattern example: Scenario 1.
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

        std::cout << "Decorator Pattern | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Decorator Pattern example: Scenario 2.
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

        std::cout << "Decorator Pattern | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Decorator Pattern example: Scenario 3.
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

        std::cout << "Decorator Pattern | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Decorator Pattern example: Scenario 4.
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

        std::cout << "Decorator Pattern | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Decorator Pattern example: Scenario 5.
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

        std::cout << "Decorator Pattern | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## Test Plan

## Overview
Demonstrates the Decorator Pattern using an `Engine` struct with a `std::variant`-based `Mode` (`Ready`/`Busy`) that models dynamically adding behavior (work-counting) only when a decorating state (`Busy`) is active. The engine processes a sequence of string commands and counts work units only while decorated with the `Busy` state.

## Unit Under Test
- **File:** `decorator-pattern.cpp`
- **Pattern:** Decorator
- **Key Types/Functions:** `Engine`, `Mode`, `Ready`, `Busy`, `Engine::apply`

## Test Cases

### TC-01: Normal operation — start, work twice, stop produces handled=2
- **Given:** A default-constructed `Engine` with `mode=Ready{}` and `handled=0`
- **When:** `apply("start")`, `apply("work")`, `apply("work")`, `apply("stop")` are called in order
- **Then:** `engine.handled` equals `2` and `engine.mode` holds `Ready{}`

### TC-02: Work decoration is absent in Ready state — handled stays 0
- **Given:** `Engine` in `Ready{}` (no start issued)
- **When:** `apply("work")` is called one or more times
- **Then:** `engine.handled` remains `0`

### TC-03: Decoration (Busy state) is applied on "start" and removed on "stop"
- **Given:** A default-constructed `Engine`
- **When:** `apply("start")` is called
- **Then:** `std::holds_alternative<Busy>(engine.mode)` is `true`; after `apply("stop")` it is `false`

### TC-04: Repeated "start" does not stack decoration
- **Given:** `Engine` in `Busy{}` after `apply("start")`
- **When:** `apply("start")` is called again, then `apply("work")`
- **Then:** `engine.handled` equals `1`; there is no double-decoration effect

### TC-05: Unknown operation string is a no-op at both decoration levels
- **Given:** `Engine` in any state
- **When:** `apply("wrap")` or `apply("")` is called
- **Then:** Neither `mode` nor `handled` changes

### TC-06: Multiple decorate/undecorate cycles accumulate correctly
- **Given:** A default-constructed `Engine`
- **When:** Sequence `"start","work","stop","start","work","work","stop"` is applied
- **Then:** `engine.handled` equals `3`

## Edge Cases
- `apply("")` (empty string) must not crash; the `==` comparisons simply do not match any branch.
- `apply("Work")` (wrong case) must be treated as unknown and ignored.
- Issuing `apply("stop")` when `mode` is already `Ready{}` must not alter state.
- The `handled` counter starts at `0` and is monotonically non-decreasing during a run.

## Expected Outputs / Assertions
- Stdout line: `[DECORATOR_PATTERN] handled=2`
- `engine.handled == 2` after canonical sequence `{"start","work","work","stop"}`
- `std::holds_alternative<Busy>(engine.mode) == true` after `"start"`
- `std::holds_alternative<Ready>(engine.mode) == true` after `"stop"`
- `engine.handled == 0` when `"work"` is applied without first calling `"start"`
