# Bridge

## Pattern Analysis & Test Strategy

### What This Pattern Does
The Bridge pattern here decouples the abstraction (`Engine`) from its implementation (the `std::variant<Ready, Busy>` mode state machine) so that the two can vary independently. `Engine::apply` is the single bridge method: it dispatches a string command to the current mode variant, delegating state transitions and work-counting to whichever mode (`Ready` or `Busy`) is active, without the caller ever interacting with the variant directly.

### What to Test & How
- Verify the `Ready{}` → `Busy{}` → `Ready{}` state bridge transitions triggered by `"start"` and `"stop"` commands, using `std::holds_alternative`.
- Verify that work counting (`handled++`) is delegated only to the `Busy` side of the bridge — calling `"work"` while in `Ready{}` must leave `handled` at `0`.
- Verify that repeated `"start"` calls on an already-`Busy` engine do not corrupt the bridge state or double-count subsequent work.
- Verify multi-cycle accumulation: two separate `start→work*N→stop` cycles correctly sum into `handled`.
- Verify that unrecognized commands (`""`, `"bridge"`) pass through the bridge without altering either abstraction or implementation state.
- Testing approach: direct in-process `Engine` construction and `apply` calls; assert `engine.handled` and `std::holds_alternative<T>(engine.mode)` after each step; stdout capture to confirm `[BRIDGE_PATTERN] handled=2`.

### How the Test Cases Were Developed
TC-01 maps the canonical four-command sequence that appears in `main`, providing a baseline for the bridge's full round-trip. TC-02 isolates the `Ready`-state guard to verify the bridge correctly withholds work-counting when the implementation is not ready. TC-03 probes idempotency of `"start"`, ensuring the bridge does not accumulate extra state on duplicate activations. TC-04 and the edge case for double-`"stop"` confirm that both sides of the bridge handle no-op transitions gracefully. TC-06 chains two full cycles to verify the bridge's implementation (the variant) retains accumulated extrinsic state across repeated activations.

## Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Bridge Pattern baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace bridge_pattern {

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

    }  // namespace bridge_pattern

    int main() {
        using namespace bridge_pattern;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[BRIDGE_PATTERN] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Bridge Pattern example: Scenario 1.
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

        std::cout << "Bridge Pattern | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Bridge Pattern example: Scenario 2.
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

        std::cout << "Bridge Pattern | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Bridge Pattern example: Scenario 3.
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

        std::cout << "Bridge Pattern | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Bridge Pattern example: Scenario 4.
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

        std::cout << "Bridge Pattern | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Bridge Pattern example: Scenario 5.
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

        std::cout << "Bridge Pattern | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## Test Plan

## Overview
Demonstrates the Bridge Pattern using an `Engine` struct that decouples state management from operations via a `std::variant`-based `Mode` type (`Ready`/`Busy`). The engine transitions modes in response to string commands and tallies work units processed only in the `Busy` state.

## Unit Under Test
- **File:** `bridge-pattern.cpp`
- **Pattern:** Bridge
- **Key Types/Functions:** `Engine`, `Mode`, `Ready`, `Busy`, `Engine::apply`

## Test Cases

### TC-01: Normal operation — start, work twice, stop produces handled=2
- **Given:** A default-constructed `Engine` with `mode=Ready{}` and `handled=0`
- **When:** `apply` is called in sequence with `"start"`, `"work"`, `"work"`, `"stop"`
- **Then:** `engine.handled` equals `2` and `engine.mode` holds `Ready{}`

### TC-02: Work is ignored when engine has not been started
- **Given:** A freshly constructed `Engine` (mode is `Ready{}`)
- **When:** `apply("work")` is called without a prior `apply("start")`
- **Then:** `engine.handled` remains `0`

### TC-03: Repeated start calls are idempotent
- **Given:** An `Engine` already in `Busy{}` state after `apply("start")`
- **When:** `apply("start")` is called again, then `apply("work")`
- **Then:** `engine.handled` equals `1` (the second `"start"` has no extra effect on work counting)

### TC-04: Stop without prior start leaves engine in Ready state
- **Given:** A default-constructed `Engine` with `mode=Ready{}`
- **When:** `apply("stop")` is called
- **Then:** `engine.mode` holds `Ready{}` and `engine.handled` is `0`

### TC-05: Unrecognized operation string has no effect
- **Given:** An `Engine` in any state
- **When:** `apply("bridge")` or `apply("")` is called
- **Then:** Neither `mode` nor `handled` changes

### TC-06: Multiple start/work/stop cycles accumulate correctly
- **Given:** A default-constructed `Engine`
- **When:** The sequence `"start","work","stop","start","work","work","stop"` is applied
- **Then:** `engine.handled` equals `3`

## Edge Cases
- Empty string `""` as the operation must not panic or alter state.
- Mixed-case operations like `"Start"` are not recognized and must be treated as no-ops.
- The `handled` counter is initialized to `0` and must never become negative.
- Calling `apply` with `"stop"` while already in `Ready{}` must not cause errors.

## Expected Outputs / Assertions
- Stdout line: `[BRIDGE_PATTERN] handled=2`
- `engine.handled == 2` after the canonical four-op sequence `{"start","work","work","stop"}`
- `std::holds_alternative<Ready>(engine.mode) == true` after `"stop"`
- `std::holds_alternative<Busy>(engine.mode) == true` after `"start"`
- `engine.handled == 0` when only `"start"` followed by `"stop"` is applied
