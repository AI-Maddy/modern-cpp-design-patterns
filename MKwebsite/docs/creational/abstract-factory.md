# Abstract Factory

## Pattern Analysis & Test Strategy

### What This Pattern Does
The Abstract Factory pattern is demonstrated here through an `Engine` struct whose `mode` field is a `std::variant<Ready, Busy>`, giving the engine two distinct product-family states. The `Engine::apply` method dispatches on the operation string to switch between `Ready` and `Busy` variants, and increments the `handled` counter only while the engine holds a `Busy` state — modelling the pattern's idea that a factory produces objects only when it is in the correct operational context.

### What to Test & How
- State transitions: verify `std::holds_alternative<Busy>` after `apply("start")` and `std::holds_alternative<Ready>` after `apply("stop")` via direct field inspection.
- Work-counting guard: confirm `handled` increments by 1 for each `apply("work")` issued only while `Busy`, and stays at 0 in `Ready`.
- Happy-path accumulation: run the canonical `start, work, work, stop` sequence and assert `handled == 2`.
- Multi-cycle accumulation: run `start, work, stop, start, work, work, stop` and assert `handled == 3`.
- Unknown/empty operations: confirm neither state nor count changes for unrecognized strings.
- Output format: capture stdout and assert the exact string `[ABSTRACT_FACTORY_PATTERN] handled=2`.

### How the Test Cases Were Developed
TC-01 and TC-02 were derived directly from the four-operation `main` sequence, covering the full path and the guard-before-start edge. TC-03 and TC-04 map to the two explicit variant transitions — `Ready→Busy` and `Busy→Ready` — each being a distinct branch inside `apply`. TC-05 was introduced to verify that `handled` accumulates correctly across multiple `Busy` windows rather than resetting, while TC-06 targets the implicit else/fall-through branch that fires for any unrecognized string.

## Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Abstract Factory Pattern baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace abstract_factory_pattern {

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

    }  // namespace abstract_factory_pattern

    int main() {
        using namespace abstract_factory_pattern;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[ABSTRACT_FACTORY_PATTERN] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Abstract Factory Pattern example: Scenario 1.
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

        std::cout << "Abstract Factory Pattern | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Abstract Factory Pattern example: Scenario 2.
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

        std::cout << "Abstract Factory Pattern | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Abstract Factory Pattern example: Scenario 3.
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

        std::cout << "Abstract Factory Pattern | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Abstract Factory Pattern example: Scenario 4.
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

        std::cout << "Abstract Factory Pattern | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Abstract Factory Pattern example: Scenario 5.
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

        std::cout << "Abstract Factory Pattern | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## Test Plan

## Overview
Demonstrates the Abstract Factory pattern via an `Engine` struct that transitions between `Ready` and `Busy` states using `std::variant`, counting work items only while the engine is in the `Busy` state. A fixed sequence of operations (`start`, `work`, `work`, `stop`) drives the engine and the total handled count is printed.

## Unit Under Test
- **File:** `abstract-factory-pattern.cpp`
- **Pattern:** Abstract Factory
- **Key Types/Functions:** `Engine`, `Engine::apply`, `Mode`, `Ready`, `Busy`

## Test Cases

### TC-01: Full happy-path sequence increments handled count correctly
- **Given:** A default-constructed `Engine` (mode = `Ready`, handled = 0)
- **When:** `apply` is called with `"start"`, `"work"`, `"work"`, `"stop"` in that order
- **Then:** `engine.handled` equals 2 and the output line is `[ABSTRACT_FACTORY_PATTERN] handled=2`

### TC-02: Engine starts in Ready state and does not count work before start
- **Given:** A default-constructed `Engine`
- **When:** `apply("work")` is called without a prior `apply("start")`
- **Then:** `engine.handled` remains 0 (work is ignored when mode is `Ready`)

### TC-03: Transitioning to Busy on "start" operation
- **Given:** A default-constructed `Engine` in `Ready` mode
- **When:** `apply("start")` is called
- **Then:** `std::holds_alternative<Busy>(engine.mode)` returns `true`

### TC-04: Transitioning back to Ready on "stop" operation
- **Given:** An `Engine` that has had `apply("start")` called
- **When:** `apply("stop")` is called
- **Then:** `std::holds_alternative<Ready>(engine.mode)` returns `true` and subsequent `apply("work")` calls do not increment `handled`

### TC-05: Multiple start/stop cycles accumulate handled count across Busy windows
- **Given:** A default-constructed `Engine`
- **When:** The sequence `start, work, stop, start, work, work, stop` is applied
- **Then:** `engine.handled` equals 3

### TC-06: Unknown/unrecognized operation string leaves state unchanged
- **Given:** An `Engine` in `Ready` state
- **When:** `apply("pause")` or any string other than `"start"`, `"stop"`, or `"work"` is called
- **Then:** Mode remains `Ready` and `handled` stays unchanged

## Edge Cases
- Calling `apply("stop")` on an already-`Ready` engine (no-op, should not crash)
- Calling `apply("start")` on an already-`Busy` engine (re-assigns `Busy`, handled count unchanged for that call)
- Empty operation string `apply("")` — neither branch matches, state and count unchanged
- Calling `apply("work")` immediately after `apply("stop")` — should not increment `handled`
- Very long sequence of alternating `start`/`stop` with no `work` in between — `handled` must remain 0

## Expected Outputs / Assertions
- Program exits with return code `0`
- Stdout contains exactly: `[ABSTRACT_FACTORY_PATTERN] handled=2`
- `engine.handled` is `2` after the four-operation sequence defined in `main`
- `engine.mode` holds `Ready` after the final `"stop"` operation
