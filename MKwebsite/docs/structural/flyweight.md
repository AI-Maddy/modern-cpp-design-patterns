# Flyweight

## Pattern Analysis & Test Strategy

### What This Pattern Does
The Flyweight pattern here separates intrinsic shared state (`Mode` variant — `Ready{}` or `Busy{}`) from extrinsic per-instance state (`handled` counter). The `Engine::apply` method operates on the shared intrinsic `Mode` variant, transitioning it between the two reusable states without duplicating the state definition. `handled` accumulates as extrinsic state that is contextually associated with the engine instance across `Busy` windows, demonstrating the Flyweight principle that the shared intrinsic object is reused while extrinsic context varies per call.

### What to Test & How
- Verify intrinsic state transitions: `apply("start")` sets `mode` to the shared `Busy{}` type; `apply("stop")` returns it to `Ready{}`.
- Verify extrinsic `handled` accumulates only during `Busy` intrinsic state — `"work"` in `Ready{}` leaves it unchanged.
- Verify the `Mode` variant is reused across multiple `start`/`stop` cycles (no new type instantiation creates unexpected behavior).
- Verify duplicate `"start"` calls do not multiply the extrinsic count per work unit — the shared intrinsic state must be idempotent to activate.
- Verify that unrecognized commands leave both intrinsic and extrinsic state unchanged.
- Verify multi-cycle extrinsic accumulation: two separate `Busy` windows correctly sum their work units.
- Testing approach: in-process `Engine` calls; `std::holds_alternative` for intrinsic state; `engine.handled` for extrinsic state; stdout capture for `[FLYWEIGHT_PATTERN] handled=2`.

### How the Test Cases Were Developed
TC-01 maps the canonical four-command sequence to verify baseline intrinsic/extrinsic separation. TC-02 specifically tests that the extrinsic `handled` counter is not incremented when the intrinsic state is `Ready{}` — the key Flyweight invariant that extrinsic work is gated by intrinsic state. TC-03 and TC-04 verify the two intrinsic state transitions. TC-05 confirms that unrecognized commands leave both state dimensions unchanged. TC-06 validates multi-cycle extrinsic accumulation, checking that the shared intrinsic variant type correctly reactivates for a second `Busy` window without corrupting the extrinsic total.

## Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Flyweight Pattern baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace flyweight_pattern {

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

    }  // namespace flyweight_pattern

    int main() {
        using namespace flyweight_pattern;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[FLYWEIGHT_PATTERN] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Flyweight Pattern example: Scenario 1.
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

        std::cout << "Flyweight Pattern | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Flyweight Pattern example: Scenario 2.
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

        std::cout << "Flyweight Pattern | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Flyweight Pattern example: Scenario 3.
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

        std::cout << "Flyweight Pattern | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Flyweight Pattern example: Scenario 4.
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

        std::cout << "Flyweight Pattern | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Flyweight Pattern example: Scenario 5.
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

        std::cout << "Flyweight Pattern | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## Test Plan

## Overview
Demonstrates the Flyweight Pattern using an `Engine` struct with a shared `std::variant`-based `Mode` (`Ready`/`Busy`) that represents intrinsic shared state. The `handled` counter acts as extrinsic state accumulated while the engine is in the shared `Busy` mode.

## Unit Under Test
- **File:** `flyweight-pattern.cpp`
- **Pattern:** Flyweight
- **Key Types/Functions:** `Engine`, `Mode`, `Ready`, `Busy`, `Engine::apply`

## Test Cases

### TC-01: Normal operation — start, work twice, stop produces handled=2
- **Given:** A default-constructed `Engine` with `mode=Ready{}` and `handled=0`
- **When:** `apply("start")`, `apply("work")`, `apply("work")`, `apply("stop")` are called
- **Then:** `engine.handled` equals `2` and `engine.mode` holds `Ready{}`

### TC-02: Extrinsic work-count is not accumulated in Ready state
- **Given:** `Engine` with `mode=Ready{}` (intrinsic state is "not busy")
- **When:** `apply("work")` is called without first applying `"start"`
- **Then:** `engine.handled` stays `0`

### TC-03: Start sets the shared intrinsic state to Busy
- **Given:** `Engine` in `Ready{}` state
- **When:** `apply("start")` is called
- **Then:** `std::holds_alternative<Busy>(engine.mode)` is `true`

### TC-04: Stop restores intrinsic state to Ready
- **Given:** `Engine` in `Busy{}` state
- **When:** `apply("stop")` is called
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is `true`

### TC-05: Unrecognized command leaves both intrinsic and extrinsic state unchanged
- **Given:** `Engine` in any state
- **When:** `apply("flyweight")` or `apply("")` is called
- **Then:** `mode` and `handled` are unmodified

### TC-06: Extrinsic counter accumulates across multiple Busy cycles
- **Given:** A default-constructed `Engine`
- **When:** Sequence `"start","work","stop","start","work","work","stop"` is applied
- **Then:** `engine.handled` equals `3`

## Edge Cases
- The same `Mode` variant type is reused across calls, demonstrating shared intrinsic state reuse.
- Calling `apply("start")` multiple times in succession must not add extra increments per `"work"`.
- An empty `string_view` must not crash or alter the engine's state.
- Case-sensitive comparisons mean `"Work"` is ignored by the engine.

## Expected Outputs / Assertions
- Stdout line: `[FLYWEIGHT_PATTERN] handled=2`
- `engine.handled == 2` after canonical sequence `{"start","work","work","stop"}`
- `std::holds_alternative<Busy>(engine.mode) == true` after `"start"`
- `std::holds_alternative<Ready>(engine.mode) == true` after `"stop"`
- `engine.handled == 0` when only `"start"` and `"stop"` are applied
