# Facade

## Pattern Analysis & Test Strategy

### What This Pattern Does
The Facade pattern here provides a single simplified entry point — `Engine::apply` — that hides the complexity of the `std::variant<Ready, Busy>` mode state machine from callers. Clients submit plain string commands (`"start"`, `"work"`, `"stop"`) to the facade without ever touching the variant types, the `std::holds_alternative` checks, or the `handled` increment logic directly. The facade orchestrates the underlying subsystem and silently filters out requests (like `"work"` in `Ready{}` state) that the subsystem is not ready to handle.

### What to Test & How
- Verify that the facade correctly routes `"start"` to transition the subsystem to `Busy{}`.
- Verify that the facade routes `"work"` to increment `handled` only while the subsystem is in `Busy{}`.
- Verify that the facade routes `"stop"` to return the subsystem to `Ready{}`.
- Verify that the facade silently absorbs `"work"` when the subsystem is in `Ready{}` — the facade does not propagate premature requests.
- Verify that unrecognized commands passed to the facade leave subsystem state unchanged — the facade acts as a filter.
- Verify multi-cycle accumulation across two facade open/close sequences.
- Testing approach: in-process `Engine` construction; observe `engine.handled` and `std::holds_alternative` after each `apply` call; stdout capture to confirm `[FACADE_PATTERN] handled=2`.

### How the Test Cases Were Developed
TC-01 maps the canonical `main` sequence through the facade to confirm correct end-to-end handling. TC-02 tests the facade's filtering role: `"work"` while idle must be silently absorbed without the caller being aware of the rejection. TC-03 and TC-04 verify that the facade correctly triggers the two subsystem state transitions (`Ready→Busy` and `Busy→Ready`). TC-05 verifies the facade's unknown-command filter. TC-06 validates multi-cycle accumulation to confirm the facade does not reset the subsystem's extrinsic `handled` count between open/close cycles.

## Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Facade Pattern baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace facade_pattern {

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

    }  // namespace facade_pattern

    int main() {
        using namespace facade_pattern;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[FACADE_PATTERN] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Facade Pattern example: Scenario 1.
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

        std::cout << "Facade Pattern | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Facade Pattern example: Scenario 2.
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

        std::cout << "Facade Pattern | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Facade Pattern example: Scenario 3.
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

        std::cout << "Facade Pattern | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Facade Pattern example: Scenario 4.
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

        std::cout << "Facade Pattern | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Facade Pattern example: Scenario 5.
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

        std::cout << "Facade Pattern | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## Test Plan

## Overview
Demonstrates the Facade Pattern using an `Engine` struct that hides the complexity of a `std::variant`-based mode state machine (`Ready`/`Busy`) behind a single `apply` interface. Clients drive the engine with simple string commands without needing to manipulate the variant directly.

## Unit Under Test
- **File:** `facade-pattern.cpp`
- **Pattern:** Facade
- **Key Types/Functions:** `Engine`, `Mode`, `Ready`, `Busy`, `Engine::apply`

## Test Cases

### TC-01: Normal operation — start, work twice, stop produces handled=2
- **Given:** A default-constructed `Engine` with `mode=Ready{}` and `handled=0`
- **When:** `apply("start")`, `apply("work")`, `apply("work")`, `apply("stop")` are called in sequence
- **Then:** `engine.handled` equals `2` and `engine.mode` holds `Ready{}`

### TC-02: Work is hidden/ignored when facade is not started
- **Given:** `Engine` in `Ready{}` (the facade is idle)
- **When:** `apply("work")` is called
- **Then:** `engine.handled` remains `0`; the facade silently filters the request

### TC-03: Facade's "start" command triggers subsystem Busy state
- **Given:** A default-constructed `Engine`
- **When:** `apply("start")` is called
- **Then:** `std::holds_alternative<Busy>(engine.mode)` is `true`

### TC-04: Facade's "stop" command returns subsystem to Ready state
- **Given:** `Engine` in `Busy{}` state
- **When:** `apply("stop")` is called
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is `true`

### TC-05: Unknown command passed through facade has no visible effect
- **Given:** `Engine` in any state
- **When:** `apply("reset")` or `apply("")` is called
- **Then:** Neither `mode` nor `handled` changes

### TC-06: Multiple start/work/stop cycles accumulate total correctly
- **Given:** A default-constructed `Engine`
- **When:** Sequence `"start","work","stop","start","work","work","stop"` is applied via facade
- **Then:** `engine.handled` equals `3`

## Edge Cases
- Empty `string_view` `""` must not cause a crash or undefined behavior.
- The facade must not expose the variant internals; callers only see `apply`.
- Calling `apply("stop")` on an already-stopped engine is idempotent.
- Case-sensitive comparisons mean `"Start"` and `"WORK"` are unrecognized by the facade.

## Expected Outputs / Assertions
- Stdout line: `[FACADE_PATTERN] handled=2`
- `engine.handled == 2` after canonical sequence `{"start","work","work","stop"}`
- `std::holds_alternative<Busy>(engine.mode) == true` after `"start"`
- `std::holds_alternative<Ready>(engine.mode) == true` after `"stop"`
- `engine.handled == 0` when `"work"` is submitted without a preceding `"start"`
