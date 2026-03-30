# Expression Template Idiom

## Pattern Analysis & Test Strategy

### What This Pattern Does
The Expression Template idiom defers evaluation by encoding an expression tree as a hierarchy of template types, allowing the compiler to inline and fuse operations without materialising intermediate results. In this file, the concept is demonstrated through an `Engine` state machine: `Engine::apply` accepts a `std::string_view` command and evaluates it against the current `std::variant<Ready, Busy>` mode — `"start"` and `"stop"` transition the mode, and `"work"` increments `handled` only when the variant holds `Busy{}`, mirroring the "lazy evaluation until actually needed" spirit of expression templates.

### What to Test & How
- Verify `"start"` sets `std::holds_alternative<Busy>(engine.mode)` to `true` (in-process variant state inspection).
- Verify `"stop"` sets `std::holds_alternative<Ready>(engine.mode)` to `true` (in-process variant state inspection).
- Verify `"work"` increments `engine.handled` exactly when `holds_alternative<Busy>` is true (guard-condition test).
- Capture stdout and assert the exact string `[EXPRESSION_TEMPLATE_IDIOM] handled=2` after `{"start","work","work","stop"}`.
- Test that `"stop"` on a `"work"` call does not conflate the two operations — `"stop"` sets the mode but never touches `handled`.

### How the Test Cases Were Developed
TC-01 maps to the single canonical execution path in `main`. TC-02 isolates the guard condition by applying `"work"` before `"start"`, directly testing the `holds_alternative<Busy>` branch. TC-03 and TC-04 independently verify the two transition branches (`"start"` and `"stop"`) to give precise failure locality. TC-05 provides a negative path for unknown commands. TC-06 distinguishes `"stop"` from `"work"` by confirming that the mode-transition branch is mutually exclusive with the counter-increment branch within a single `apply` call.

## Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Expression Template Idiom baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace expression_template_idiom {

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

    }  // namespace expression_template_idiom

    int main() {
        using namespace expression_template_idiom;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[EXPRESSION_TEMPLATE_IDIOM] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Expression Template Idiom example: Scenario 1.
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

        std::cout << "Expression Template Idiom | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Expression Template Idiom example: Scenario 2.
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

        std::cout << "Expression Template Idiom | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Expression Template Idiom example: Scenario 3.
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

        std::cout << "Expression Template Idiom | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Expression Template Idiom example: Scenario 4.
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

        std::cout << "Expression Template Idiom | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Expression Template Idiom example: Scenario 5.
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

        std::cout << "Expression Template Idiom | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## Test Plan

## Overview
Demonstrates the Expression Template idiom using an `Engine` state machine that transitions between `Ready` and `Busy` modes via named string commands, incrementing a `handled` counter only when the engine is `Busy` and the command is `"work"`.

## Unit Under Test
- **File:** `expression-template-idiom.cpp`
- **Pattern:** Expression Template Idiom
- **Key Types/Functions:** `Engine`, `Engine::apply`, `Ready`, `Busy`, `Mode`

## Test Cases

### TC-01: Canonical four-operation sequence produces handled=2
- **Given:** Default `Engine` (`mode=Ready{}`, `handled=0`)
- **When:** `{"start", "work", "work", "stop"}` are applied in order
- **Then:** `engine.handled == 2` and stdout contains `[EXPRESSION_TEMPLATE_IDIOM] handled=2`

### TC-02: "work" before "start" is not counted
- **Given:** `Engine` in initial `Ready` state
- **When:** `"work"` is applied
- **Then:** `engine.handled == 0`; `holds_alternative<Busy>` is `false` so the counter branch is skipped

### TC-03: "start" switches mode to Busy
- **Given:** `Engine` with `mode = Ready{}`
- **When:** `"start"` applied
- **Then:** `std::holds_alternative<Busy>(engine.mode) == true`

### TC-04: "stop" switches mode back to Ready
- **Given:** `Engine` in `Busy` state
- **When:** `"stop"` applied
- **Then:** `std::holds_alternative<Ready>(engine.mode) == true`

### TC-05: Unrecognised command leaves state unchanged
- **Given:** `Engine` in `Busy` state
- **When:** `"idle"` (unknown op) applied
- **Then:** `engine.mode` still `Busy{}` and `engine.handled` unchanged

### TC-06: "work" is not counted on the same call that triggers "stop"
- **Given:** `Engine` in `Busy` state
- **When:** `"stop"` is applied
- **Then:** The `"stop"` branch sets mode to `Ready{}`; the `"work"` counter branch is not triggered because `op != "work"`

## Edge Cases
- Applying `"start"` twice in a row: `mode` remains `Busy{}`; no double-counting
- Long sequence of `"work"` calls while `Busy`: `handled` increments linearly
- Empty string operation: falls through all branches silently
- `"stop"` on an already-`Ready` engine: assigns `Ready{}` again; no effect on `handled`

## Expected Outputs / Assertions
- stdout: `[EXPRESSION_TEMPLATE_IDIOM] handled=2`
- `engine.handled == 2` after `{"start","work","work","stop"}`
- `engine.handled == 0` if only `{"work"}` applied
- Initial `mode` is `Ready{}`
- After `"start"` mode is `Busy{}`; after `"stop"` mode is `Ready{}`
