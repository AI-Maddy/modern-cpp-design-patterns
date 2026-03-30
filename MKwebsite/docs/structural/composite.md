# Composite

## Pattern Analysis & Test Strategy

### What This Pattern Does
The Composite pattern here models a uniform interface over both single and grouped operations: `Engine::apply` treats each string command identically regardless of whether it represents a leaf operation (`"work"`) or a lifecycle command (`"start"`, `"stop"`) that could conceptually control a group. The `std::variant<Ready, Busy>` mode acts as the composite node's internal state, and `handled` counts the units that pass the uniform interface, demonstrating that the same `apply` entry point serves both leaf-level work and composite lifecycle transitions.

### What to Test & How
- Verify that `apply("start")` and `apply("stop")` correctly transition `mode` between `Ready{}` and `Busy{}` using `std::holds_alternative`.
- Verify that `apply("work")` increments `handled` only in the `Busy{}` composite-active state.
- Verify that `apply("work")` in `Ready{}` state is a no-op — the composite interface silently discards leaf operations when the composite is not active.
- Verify idempotency of `apply("start")` on an already-`Busy` engine to confirm the composite does not double-nest.
- Verify that unknown commands pass through the uniform interface without corrupting composite state.
- Verify multi-cycle accumulation: the composite interface correctly totals leaf operations across multiple active windows.
- Testing approach: in-process `Engine` construction with direct `apply` calls; `std::holds_alternative` for state assertions; stdout capture for `[COMPOSITE_PATTERN] handled=2`.

### How the Test Cases Were Developed
TC-01 maps to the canonical main-program sequence, exercising the full composite lifecycle. TC-02 isolates the leaf-in-inactive-composite guard, which is the key Composite behavior: leaf operations must be transparent when the composite is not active. TC-03 tests idempotency of composite activation, preventing a double-nested active state. TC-04 and TC-05 cover the two remaining branches: stop-when-idle and unknown-command-no-op. TC-06 chains two complete cycles to verify the composite correctly accumulates leaf-operation totals across multiple activations without a reset bug.

## Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Composite Pattern baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace composite_pattern {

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

    }  // namespace composite_pattern

    int main() {
        using namespace composite_pattern;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[COMPOSITE_PATTERN] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Composite Pattern example: Scenario 1.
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

        std::cout << "Composite Pattern | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Composite Pattern example: Scenario 2.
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

        std::cout << "Composite Pattern | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Composite Pattern example: Scenario 3.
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

        std::cout << "Composite Pattern | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Composite Pattern example: Scenario 4.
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

        std::cout << "Composite Pattern | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Composite Pattern example: Scenario 5.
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

        std::cout << "Composite Pattern | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## Test Plan

## Overview
Demonstrates the Composite Pattern using an `Engine` struct with a `std::variant`-based `Mode` (`Ready`/`Busy`) that models a uniform interface over leaf and composite operations. The engine counts work units handled only when in the `Busy` state, illustrating uniform treatment of single operations and groups.

## Unit Under Test
- **File:** `composite-pattern.cpp`
- **Pattern:** Composite
- **Key Types/Functions:** `Engine`, `Mode`, `Ready`, `Busy`, `Engine::apply`

## Test Cases

### TC-01: Normal operation — start, work twice, stop produces handled=2
- **Given:** A default-constructed `Engine` with `mode=Ready{}` and `handled=0`
- **When:** `apply` is called in order with `"start"`, `"work"`, `"work"`, `"stop"`
- **Then:** `engine.handled` equals `2` and `engine.mode` holds `Ready{}`

### TC-02: Work is silently ignored in Ready state
- **Given:** `Engine` with `mode=Ready{}`
- **When:** `apply("work")` is called before any `apply("start")`
- **Then:** `engine.handled` remains `0`

### TC-03: Repeated start transitions are safe
- **Given:** `Engine` in `Busy{}` state
- **When:** `apply("start")` is called again, followed by `apply("work")`
- **Then:** `engine.handled` is `1`; no double-increment due to redundant start

### TC-04: Stop returns engine to Ready state
- **Given:** `Engine` in `Busy{}` state after `apply("start")`
- **When:** `apply("stop")` is called
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is `true`

### TC-05: Unknown command is a no-op
- **Given:** `Engine` in any state
- **When:** `apply("compose")` or `apply("")` is called
- **Then:** Neither `mode` nor `handled` is modified

### TC-06: Multiple lifecycle cycles accumulate total correctly
- **Given:** A default-constructed `Engine`
- **When:** Sequence `"start","work","stop","start","work","work","stop"` is applied
- **Then:** `engine.handled` equals `3`

## Edge Cases
- Calling `apply` with a null-like empty `string_view` must not crash.
- `handled` is never decremented; it only increments on `"work"` while `Busy`.
- Case sensitivity: `"Work"` is not the same as `"work"` and must have no effect.
- Calling `apply("stop")` when already in `Ready{}` must remain a no-op.

## Expected Outputs / Assertions
- Stdout line: `[COMPOSITE_PATTERN] handled=2`
- `engine.handled == 2` after the canonical four-op sequence
- `std::holds_alternative<Busy>(engine.mode) == true` immediately after `"start"`
- `std::holds_alternative<Ready>(engine.mode) == true` immediately after `"stop"`
- `engine.handled == 0` when no `"work"` operations are applied while `Busy`
