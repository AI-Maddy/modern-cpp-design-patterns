# Adapter

## Pattern Analysis & Test Strategy

### What This Pattern Does
The Adapter pattern here wraps an incompatible `std::variant`-based mode state machine (`Ready`/`Busy`) inside the `Engine::apply` interface so that clients can issue plain string commands (`"start"`, `"work"`, `"stop"`) without knowing the underlying variant types. The `apply` function translates each string command into the appropriate state transition or side-effect — incrementing `handled` only when the variant holds `Busy{}` — effectively adapting the variant API to a uniform string-command interface.

### What to Test & How
- Verify that `apply("start")` transitions `mode` from `Ready{}` to `Busy{}` via `std::holds_alternative<Busy>`.
- Verify that `apply("work")` increments `handled` only while `mode` holds `Busy{}`.
- Verify that `apply("stop")` transitions `mode` back to `Ready{}` and that subsequent `"work"` calls are ignored.
- Verify that `apply("work")` before any `"start"` leaves `handled` at `0` (adapter guards the incompatible state).
- Verify that duplicate `"start"` calls are idempotent — a single `"work"` after two `"start"` commands increments `handled` by exactly `1`.
- Verify multi-cycle accumulation: `handled` correctly sums work units across separate `Busy` windows.
- Verify that unknown commands (including empty string) are silently ignored with no state change.
- Testing approach: unit-level in-process calls directly on `Engine`; assert `engine.handled` and `std::holds_alternative<T>(engine.mode)` after each sequence; capture stdout to confirm the `[ADAPTER_PATTERN] handled=2` line.

### How the Test Cases Were Developed
TC-01 maps the canonical happy path documented in `main` to confirm the baseline `handled=2` and final `Ready{}` state. TC-02 and TC-05 cover the two guard conditions in `apply`: the "work in Ready state" branch and the "unrecognized command" branch respectively, ensuring each adapter translation path is exercised. TC-03 probes the idempotency of `"start"` on an already-`Busy` engine to confirm no double-counting regression. TC-04 tests the no-op behavior of `"stop"` when already in `Ready{}`. TC-06 chains two complete cycles to verify that `handled` accumulates additively, catching any state-reset bug that would zero the counter on the second `"start"`.

## Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Adapter Pattern baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace adapter_pattern {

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

    }  // namespace adapter_pattern

    int main() {
        using namespace adapter_pattern;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[ADAPTER_PATTERN] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Adapter Pattern example: Scenario 1.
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

        std::cout << "Adapter Pattern | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Adapter Pattern example: Scenario 2.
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

        std::cout << "Adapter Pattern | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Adapter Pattern example: Scenario 3.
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

        std::cout << "Adapter Pattern | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Adapter Pattern example: Scenario 4.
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

        std::cout << "Adapter Pattern | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Adapter Pattern example: Scenario 5.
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

        std::cout << "Adapter Pattern | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## Test Plan

## Overview
Demonstrates the Adapter Pattern using an `Engine` struct that wraps a `std::variant`-based mode state machine. The engine transitions between `Ready` and `Busy` states and counts work units processed only while in the `Busy` state.

## Unit Under Test
- **File:** `adapter-pattern.cpp`
- **Pattern:** Adapter
- **Key Types/Functions:** `Engine`, `Mode`, `Ready`, `Busy`, `Engine::apply`

## Test Cases

### TC-01: Normal operation — start, work twice, stop produces handled=2
- **Given:** A default-constructed `Engine` with `mode=Ready{}` and `handled=0`
- **When:** `apply` is called in sequence with `"start"`, `"work"`, `"work"`, `"stop"`
- **Then:** `engine.handled` equals `2` and `engine.mode` holds `Ready{}`

### TC-02: Work is ignored when engine has not been started
- **Given:** A default-constructed `Engine` (mode is `Ready{}`)
- **When:** `apply("work")` is called without a prior `apply("start")`
- **Then:** `engine.handled` remains `0`

### TC-03: Consecutive start calls do not double-count work
- **Given:** An `Engine` already in `Busy{}` state
- **When:** `apply("start")` is called again, then `apply("work")` is called once
- **Then:** `engine.handled` equals `1` (no double increment from duplicate start)

### TC-04: Stop without prior start leaves engine in Ready state
- **Given:** A default-constructed `Engine` (`mode=Ready{}`)
- **When:** `apply("stop")` is called
- **Then:** `engine.mode` still holds `Ready{}` and `engine.handled` is `0`

### TC-05: Unknown/unrecognized operation string has no state effect
- **Given:** An `Engine` in `Ready{}` state
- **When:** `apply("pause")` or `apply("")` is called
- **Then:** `engine.mode` remains `Ready{}` and `engine.handled` remains `0`

### TC-06: Work accumulates correctly across multiple start/stop cycles
- **Given:** A default-constructed `Engine`
- **When:** The sequence `"start","work","stop","start","work","work","stop"` is applied
- **Then:** `engine.handled` equals `3`

## Edge Cases
- Calling `apply("")` (empty string) should not crash and should not alter state.
- Calling `apply("work")` repeatedly in `Ready` state must never increment `handled`.
- Calling `apply("start")` multiple times in succession must be idempotent with respect to subsequent work counting.
- The `handled` counter starts at `0` and must never go negative.
- Operation string comparisons are case-sensitive; `"Start"` or `"WORK"` must be treated as unknown ops.

## Expected Outputs / Assertions
- Stdout line: `[ADAPTER_PATTERN] handled=2`
- `engine.handled == 2` after the canonical four-op sequence `{"start","work","work","stop"}`
- `std::holds_alternative<Ready>(engine.mode) == true` after `"stop"`
- `std::holds_alternative<Busy>(engine.mode) == true` after `"start"`
- `engine.handled == 0` when only `"start"` and `"stop"` are applied with no intervening `"work"`
