# Strategy

## Pattern Analysis & Test Strategy

### What This Pattern Does
The Strategy pattern is demonstrated by an `Engine` struct that selects a processing strategy at runtime based on its `std::variant<Ready, Busy>` mode: in `Ready` mode the engine uses a "do-nothing" strategy for "work" operations, while in `Busy` mode it uses an "increment" strategy. The "start" and "stop" operations switch the active strategy by changing the variant's active type. The `apply` method is the context that delegates to whichever strategy is currently selected, keeping the two strategies (`Ready`-mode logic and `Busy`-mode logic) interchangeable and decoupled from the caller.

### What to Test & How
- Verify the canonical strategy sequence `{start, work, work, stop}` selects the "increment" strategy twice, giving `handled == 2` and final mode `Ready` — in-process field inspection.
- Verify the initial active strategy is the "do-nothing" strategy (Ready, handled=0).
- Verify the "do-nothing" strategy correctly ignores "work" — `handled` stays 0 when strategy is Ready.
- Verify the strategy switch triggered by "start" (to "increment" strategy) in isolation.
- Verify the strategy switch triggered by "stop" (back to "do-nothing" strategy) in isolation.
- Verify the "increment" strategy accumulates correctly to N with N "work" calls.
- Verify that supplying an unrecognised string leaves the active strategy and `handled` unchanged.
- Capture stdout and assert the exact expected line.

### How the Test Cases Were Developed
TC-01 exercises the complete strategy-switch cycle from `main()`: switch to increment strategy, apply it twice, switch back to do-nothing. TC-02 verifies the initial strategy selection before any switching occurs. TC-03 tests the do-nothing strategy's rejection of "work" — the essential distinction that confirms two different strategies are active at different times. TC-04 and TC-05 isolate each strategy-switch operation atomically to prevent one broken switch from hiding inside the full sequence. TC-06 runs the increment strategy N=5 times to confirm unbounded accumulation. TC-07 confirms that neither strategy responds to unrecognised inputs.

## Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Strategy Pattern baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace strategy_pattern {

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

    }  // namespace strategy_pattern

    int main() {
        using namespace strategy_pattern;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[STRATEGY_PATTERN] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Strategy Pattern example: Scenario 1.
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

        std::cout << "Strategy Pattern | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Strategy Pattern example: Scenario 2.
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

        std::cout << "Strategy Pattern | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Strategy Pattern example: Scenario 3.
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

        std::cout << "Strategy Pattern | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Strategy Pattern example: Scenario 4.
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

        std::cout << "Strategy Pattern | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Strategy Pattern example: Scenario 5.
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

        std::cout << "Strategy Pattern | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## Test Plan

## Overview
Demonstrates the Strategy pattern using an `Engine` struct that selects its processing strategy based on its `std::variant<Ready, Busy>` mode, executing the "work" strategy only while in the `Busy` mode and using "start"/"stop" commands to switch between available strategies.

## Unit Under Test
- **File:** `strategy-pattern.cpp`
- **Pattern:** Strategy
- **Key Types/Functions:** `Engine`, `Ready`, `Busy`, `Mode`, `Engine::apply`

## Test Cases

### TC-01: Canonical start-work-work-stop sequence produces handled=2
- **Given:** A default-constructed `Engine` (mode=Ready, handled=0)
- **When:** `apply` is called with `{"start", "work", "work", "stop"}`
- **Then:** `engine.handled == 2` and mode is `Ready`

### TC-02: Default strategy is Ready, handled=0
- **Given:** A freshly constructed `Engine`
- **When:** State fields are read
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is true and `engine.handled == 0`

### TC-03: Ready strategy ignores "work" commands
- **Given:** An `Engine` in `Ready` state (Ready strategy active)
- **When:** `apply("work")` is called
- **Then:** `engine.handled` stays 0 because the Ready strategy does not process work

### TC-04: "start" switches the active strategy from Ready to Busy
- **Given:** An `Engine` in `Ready` state
- **When:** `apply("start")` is called
- **Then:** `std::holds_alternative<Busy>(engine.mode)` is true

### TC-05: "stop" switches the active strategy from Busy back to Ready
- **Given:** An `Engine` in `Busy` state
- **When:** `apply("stop")` is called
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is true

### TC-06: Busy strategy processes each "work" command once
- **Given:** An `Engine` in `Busy` state
- **When:** `apply("work")` is called 3 times
- **Then:** `engine.handled == 3`

### TC-07: Unknown command does not change the active strategy
- **Given:** An `Engine` in `Busy` state with `handled == 1`
- **When:** `apply("skip")` is called
- **Then:** Mode remains `Busy` and `handled` remains 1

### TC-08: Printed output matches expected strategy tag and count
- **Given:** The standard `main()` sequence executes
- **When:** The program runs to completion
- **Then:** stdout contains exactly `[STRATEGY_PATTERN] handled=2`

## Edge Cases
- Switching from Busy back to Ready and then issuing "work" gives no additional increment
- Switching to Busy twice in a row does not double-count work
- An empty operation string does not match any strategy selection or execution branch
- Strategy switch via "start"/"stop" does not reset the `handled` counter

## Expected Outputs / Assertions
- `engine.handled == 2` after the canonical four-operation sequence
- `std::holds_alternative<Ready>(engine.mode)` is true after final "stop"
- stdout line: `[STRATEGY_PATTERN] handled=2\n`
- `engine.handled == 0` immediately after construction
