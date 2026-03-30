# Prototype

## Pattern Analysis & Test Strategy

### What This Pattern Does
The Prototype pattern is illustrated by an `Engine` struct whose `mode` (`std::variant<Ready, Busy>`) and `handled` counter can be copied at any point in the engine's lifecycle — the copy produces an independent prototype that carries forward the original's exact state. The `Engine::apply` method governs state transitions and work counting, so cloning an engine mid-sequence lets callers branch from a known checkpoint without rerunning the full setup sequence.

### What to Test & How
- Basic state transitions: assert variant holds `Busy` after `apply("start")` and `Ready` after `apply("stop")`, using `std::holds_alternative`.
- Work counting guard: call `apply("work")` before `start` and verify `handled` stays at 0.
- Clone independence: copy an engine in `Busy` state, call `apply("work")` on the clone only, and assert the original's `handled` is unchanged.
- Clone fidelity: verify the copy's `mode` and `handled` match the original's at the moment of copying.
- Full happy-path sequence: run `start, work, work, stop` and assert `handled == 2` and stdout equals `[PROTOTYPE_PATTERN] handled=2`.
- Multi-cycle accumulation: apply `start, work, stop, start, work, work, stop` and assert `handled == 3`.

### How the Test Cases Were Developed
TC-01 is taken directly from the `main` sequence and serves as the primary regression check. TC-02 and TC-03 are the prototype-specific cases: they test that a value-copied `Engine` both faithfully mirrors the original's state and remains fully independent after the copy — the two properties that define a correct prototype clone. TC-04 covers the work-guard path, while TC-05 verifies the stop-transition and its side-effect of silencing subsequent work. TC-06 targets the implicit no-op path for unrecognised operation strings.

## Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Prototype Pattern baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace prototype_pattern {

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

    }  // namespace prototype_pattern

    int main() {
        using namespace prototype_pattern;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[PROTOTYPE_PATTERN] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Prototype Pattern example: Scenario 1.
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

        std::cout << "Prototype Pattern | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Prototype Pattern example: Scenario 2.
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

        std::cout << "Prototype Pattern | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Prototype Pattern example: Scenario 3.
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

        std::cout << "Prototype Pattern | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Prototype Pattern example: Scenario 4.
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

        std::cout << "Prototype Pattern | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Prototype Pattern example: Scenario 5.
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

        std::cout << "Prototype Pattern | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## Test Plan

## Overview
Demonstrates the Prototype pattern via an `Engine` struct in the `prototype_pattern` namespace that manages `Ready`/`Busy` state transitions using `std::variant`, counting work operations only when in `Busy` state. A fixed four-operation sequence drives the engine, and the handled count is printed — modelling an engine that can be cloned (prototyped) at any point in its lifecycle.

## Unit Under Test
- **File:** `prototype-pattern.cpp`
- **Pattern:** Prototype
- **Key Types/Functions:** `Engine`, `Engine::apply`, `Mode`, `Ready`, `Busy`

## Test Cases

### TC-01: Happy-path sequence results in handled count of 2
- **Given:** A default-constructed `Engine` (mode = `Ready`, handled = 0)
- **When:** `apply("start")`, `apply("work")`, `apply("work")`, `apply("stop")` are called
- **Then:** `engine.handled` equals `2` and stdout contains `[PROTOTYPE_PATTERN] handled=2`

### TC-02: Clone of a Busy engine preserves mode and handled count
- **Given:** An `Engine` in `Busy` state with `handled = 1` (after `start` and one `work`)
- **When:** A copy of the engine is made (value copy, since `Engine` is copyable)
- **Then:** The copy has the same `mode` (`Busy`) and same `handled` count (`1`)

### TC-03: Modifying the clone does not affect the original
- **Given:** An original `Engine` and a copy (prototype clone) of it
- **When:** `apply("work")` is called on the clone only
- **Then:** Clone's `handled` increments; original's `handled` remains unchanged

### TC-04: Work is ignored in Ready state
- **Given:** A fresh `Engine` in `Ready` state
- **When:** `apply("work")` is called without prior `apply("start")`
- **Then:** `handled` remains `0`

### TC-05: "stop" transitions Busy engine back to Ready and prevents further counting
- **Given:** `Engine` in `Busy` state
- **When:** `apply("stop")` followed by `apply("work")` is called
- **Then:** Mode is `Ready`; `handled` does not increment from the post-stop `work`

### TC-06: Unrecognized operation string leaves state and count unchanged
- **Given:** `Engine` in `Ready` state
- **When:** `apply("clone")` or any unrecognized string is called
- **Then:** Mode stays `Ready`, `handled` stays `0`

## Edge Cases
- Copy of a `Ready` engine — both original and clone start independent with `handled = 0`
- Repeated `apply("start")` — mode remains `Busy`; no double-counting occurs
- `apply("stop")` on already-`Ready` engine — no crash, no state change
- Empty string operation `apply("")` — no state transition, no count increment
- Long sequence of `work` operations while `Busy` — `handled` increments once per `work`

## Expected Outputs / Assertions
- Program exits with return code `0`
- Stdout contains exactly: `[PROTOTYPE_PATTERN] handled=2`
- `engine.handled` equals `2` after the four-operation sequence in `main`
- `engine.mode` holds `Ready{}` after the final `"stop"` call
