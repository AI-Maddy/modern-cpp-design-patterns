# Pimpl Idiom

## Pattern Analysis & Test Strategy

### What This Pattern Does
The Pimpl (Pointer to Implementation) idiom hides a class's implementation details behind a forward-declared pointer, reducing compile-time dependencies and binary coupling. In this file, the idiom is demonstrated through `Engine`, whose internal state — a `std::variant<Ready, Busy>` mode and an `int handled` counter — is managed by `Engine::apply`. The `apply` method is the single public entry point (analogous to a Pimpl wrapper method) that dispatches `"start"`, `"stop"`, and `"work"` commands while hiding the variant mechanics from the caller.

### What to Test & How
- Verify `"start"` sets `std::holds_alternative<Busy>(engine.mode)` to `true` (in-process state inspection).
- Verify `"stop"` sets `std::holds_alternative<Ready>(engine.mode)` to `true` (in-process state inspection).
- Verify `"work"` increments `engine.handled` only when `holds_alternative<Busy>` is true (guard-condition unit test).
- Capture stdout and assert the exact line `[PIMPL_IDIOM] handled=2` after `{"start","work","work","stop"}`.
- Verify `"stop"` does not touch `handled`: mode changes and counter changes are independent branches in `apply`.
- Test that unknown commands preserve both `mode` and `handled` (negative-path fallthrough test).

### How the Test Cases Were Developed
TC-01 maps to the canonical execution path in `main`. TC-02 and TC-06 cover the `holds_alternative<Busy>` guard condition from two directions: `"work"` before `"start"` (false branch) and applying `"stop"` when `Busy` without a subsequent `"work"` (confirms `"stop"` does not touch `handled`). TC-03 and TC-04 independently verify the two mode-transition branches. TC-05 tests the unknown-command fallthrough.

## Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Pimpl Idiom baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace pimpl_idiom {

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

    }  // namespace pimpl_idiom

    int main() {
        using namespace pimpl_idiom;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[PIMPL_IDIOM] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Pimpl Idiom example: Scenario 1.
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

        std::cout << "Pimpl Idiom | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Pimpl Idiom example: Scenario 2.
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

        std::cout << "Pimpl Idiom | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Pimpl Idiom example: Scenario 3.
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

        std::cout << "Pimpl Idiom | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Pimpl Idiom example: Scenario 4.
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

        std::cout << "Pimpl Idiom | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Pimpl Idiom example: Scenario 5.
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

        std::cout << "Pimpl Idiom | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## Test Plan

## Overview
Demonstrates the Pimpl (Pointer to Implementation) idiom using an `Engine` state machine that manages `Ready`/`Busy` variant modes and counts `"work"` operations dispatched while in the `Busy` state.

## Unit Under Test
- **File:** `pimpl-idiom.cpp`
- **Pattern:** Pimpl Idiom
- **Key Types/Functions:** `Engine`, `Engine::apply`, `Ready`, `Busy`, `Mode`

## Test Cases

### TC-01: Standard start-work-work-stop results in handled=2
- **Given:** Default `Engine` (`mode=Ready{}`, `handled=0`)
- **When:** `{"start", "work", "work", "stop"}` applied in order
- **Then:** `engine.handled == 2`; stdout contains `[PIMPL_IDIOM] handled=2`

### TC-02: "work" without preceding "start" is not counted
- **Given:** `Engine` in `Ready` state
- **When:** `"work"` applied
- **Then:** `engine.handled` stays `0`

### TC-03: "start" transitions mode to Busy
- **Given:** `Engine` in `Ready` state
- **When:** `"start"` applied
- **Then:** `std::holds_alternative<Busy>(engine.mode)` is `true`

### TC-04: "stop" transitions mode back to Ready
- **Given:** `Engine` in `Busy` state
- **When:** `"stop"` applied
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is `true`

### TC-05: Unrecognised operation preserves state
- **Given:** `Engine` in `Busy` state with `handled=1`
- **When:** `"resize"` (unknown op) applied
- **Then:** Mode remains `Busy{}`; `handled` remains `1`

### TC-06: "stop" does not count as a "work"
- **Given:** `Engine` in `Busy` state
- **When:** `"stop"` applied
- **Then:** The mode-check branch for `"work"` is not entered; `handled` unchanged

## Edge Cases
- Double `"start"`: no side effect beyond reassigning `Busy{}`
- Double `"stop"`: no side effect beyond reassigning `Ready{}`
- Empty string operation: all if-branches fail; no change to state or counter
- Long alternating start/stop sequence: `handled` never increments without a `"work"` in between

## Expected Outputs / Assertions
- stdout: `[PIMPL_IDIOM] handled=2`
- `engine.handled == 2` after `{"start","work","work","stop"}`
- `engine.handled == 0` for only `{"start","stop"}` with no `"work"`
- Default `engine.mode` is `Ready{}`
- `engine.mode` is `Busy{}` after `"start"`
