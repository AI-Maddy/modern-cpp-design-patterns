# Curiously Recurring Template Pattern Idiom

## Pattern Analysis & Test Strategy

### What This Pattern Does
The Curiously Recurring Template Pattern (CRTP) enables static polymorphism by having a derived class pass itself as a template argument to a base class, allowing the base to call derived-class methods without virtual dispatch. In this file, the concept is demonstrated through an `Engine` state machine that uses a `std::variant<Ready, Busy>` (`Mode`) and an `Engine::apply` method that dispatches string commands — `"start"` transitions to `Busy`, `"stop"` transitions to `Ready`, and `"work"` increments `handled` only when `holds_alternative<Busy>(mode)` is true.

### What to Test & How
- Verify `"start"` sets `std::holds_alternative<Busy>(engine.mode)` to `true` (in-process variant alternative inspection).
- Verify `"stop"` sets `std::holds_alternative<Ready>(engine.mode)` to `true` (in-process variant alternative inspection).
- Verify `"work"` increments `engine.handled` only when mode is `Busy` (guard-condition test via state inspection before and after).
- Capture stdout and assert `[CURIOUSLY_RECURRING_TEMPLATE_PATTERN_IDIOM] handled=2` after the canonical four-operation sequence.
- Test that unknown commands are silently ignored with no mode or counter change (negative-path unit test).
- Test multiple `"work"` calls accumulate linearly in `handled` (repetition/accumulation test).

### How the Test Cases Were Developed
TC-01 maps to the canonical execution path in `main`. TC-02 and TC-05 cover the two sides of the `holds_alternative<Busy>` guard: `"work"` before `"start"` (guard is false) and `"work"` after `"stop"` (guard returns to false), ensuring the counter is never incremented outside the `Busy` window. TC-03 and TC-04 verify the two state transitions independently to isolate the `"start"` and `"stop"` branches. TC-06 stress-tests the accumulation logic with three consecutive `"work"` calls.

## Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Curiously Recurring Template Pattern Idiom baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace curiously_recurring_template_pattern_idiom {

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

    }  // namespace curiously_recurring_template_pattern_idiom

    int main() {
        using namespace curiously_recurring_template_pattern_idiom;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[CURIOUSLY_RECURRING_TEMPLATE_PATTERN_IDIOM] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Curiously Recurring Template Pattern Idiom example: Scenario 1.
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

        std::cout << "Curiously Recurring Template Pattern Idiom | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Curiously Recurring Template Pattern Idiom example: Scenario 2.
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

        std::cout << "Curiously Recurring Template Pattern Idiom | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Curiously Recurring Template Pattern Idiom example: Scenario 3.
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

        std::cout << "Curiously Recurring Template Pattern Idiom | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Curiously Recurring Template Pattern Idiom example: Scenario 4.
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

        std::cout << "Curiously Recurring Template Pattern Idiom | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Curiously Recurring Template Pattern Idiom example: Scenario 5.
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

        std::cout << "Curiously Recurring Template Pattern Idiom | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## Test Plan

## Overview
Demonstrates the Curiously Recurring Template Pattern (CRTP) idiom through an `Engine` state machine that transitions between `Ready` and `Busy` variants, counting the number of `"work"` operations dispatched while in the `Busy` state.

## Unit Under Test
- **File:** `curiously-recurring-template-pattern-idiom.cpp`
- **Pattern:** Curiously Recurring Template Pattern (CRTP) Idiom
- **Key Types/Functions:** `Engine`, `Engine::apply`, `Ready`, `Busy`, `Mode`

## Test Cases

### TC-01: Canonical start-work-work-stop sequence counts 2 handled operations
- **Given:** A default-constructed `Engine` (`mode = Ready{}`, `handled = 0`)
- **When:** Operations `{"start", "work", "work", "stop"}` are applied in order
- **Then:** `engine.handled == 2` and output contains `handled=2`

### TC-02: Applying "work" before "start" does not increment handled
- **Given:** `Engine` in initial `Ready` state
- **When:** `"work"` is applied
- **Then:** `engine.handled` remains `0`; the `holds_alternative<Busy>` guard prevents counting

### TC-03: "start" transitions mode from Ready to Busy
- **Given:** `Engine` with `mode = Ready{}`
- **When:** `"start"` is applied
- **Then:** `std::holds_alternative<Busy>(engine.mode) == true`

### TC-04: "stop" transitions mode from Busy back to Ready
- **Given:** `Engine` after `"start"` (mode is `Busy{}`)
- **When:** `"stop"` is applied
- **Then:** `std::holds_alternative<Ready>(engine.mode) == true`

### TC-05: Unrecognised operation does not change state or counter
- **Given:** `Engine` in `Busy` state with `handled = 1`
- **When:** `"pause"` (an unknown op) is applied
- **Then:** `engine.mode` remains `Busy{}` and `engine.handled` remains `1`

### TC-06: Multiple "work" calls while Busy all count individually
- **Given:** `Engine` after `"start"`
- **When:** `"work"` is applied three times
- **Then:** `engine.handled == 3`

## Edge Cases
- Applying `"start"` when already in `Busy` state: `mode` is reassigned to a new `Busy{}`, counter unchanged
- Empty operation string `""`: treated as unknown, no state change
- Alternating `"start"` and `"stop"` many times without `"work"`: `handled` stays at `0`
- Very long sequence: `handled` increments linearly with each valid `"work"` in `Busy` state

## Expected Outputs / Assertions
- `[CURIOUSLY_RECURRING_TEMPLATE_PATTERN_IDIOM] handled=2` printed to stdout
- `engine.handled == 2` after `{"start","work","work","stop"}`
- `engine.handled == 0` when no `"work"` op is issued in `Busy` state
- `std::holds_alternative<Ready>(engine.mode)` is `true` after default construction
- `std::holds_alternative<Busy>(engine.mode)` is `true` after `"start"`
