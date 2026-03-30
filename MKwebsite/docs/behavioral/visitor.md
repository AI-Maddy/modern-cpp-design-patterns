# Visitor

## Pattern Analysis & Test Strategy

### What This Pattern Does
The Visitor pattern is demonstrated by an `Engine` struct that accepts string operation visits via `Engine::apply`: each call is a "visit" where the visitor (the string itself) is dispatched to the element (the engine's current state). The `std::variant<Ready, Busy>` mode determines which state-specific behaviour is triggered by the visit — a "start" visit activates the `Busy` element, a "work" visit accepted by the `Busy` element increments `handled`, and a "stop" visit restores the `Ready` element. The visitor does not need to know the engine's internal structure; it only needs to issue the visit string.

### What to Test & How
- Verify the canonical visit sequence `{start, work, work, stop}` produces `handled == 2` and final element `Ready` — in-process field inspection.
- Verify the engine's initial element is `Ready` with `handled == 0` — no visits issued.
- Verify that a "work" visit dispatched to the `Ready` element is rejected — `handled` unchanged.
- Verify each state-switching visit in isolation: "start" activates `Busy`; "stop" activates `Ready`.
- Verify N "work" visits to the `Busy` element accumulate `handled` to N.
- Verify that an unrecognised visit string is ignored by all elements — mode and `handled` unchanged.
- Capture stdout and assert the exact output line from `main()`.

### How the Test Cases Were Developed
TC-01 exercises the full visit sequence from `main()`, covering both state-element visits (start/stop) and work-element visits (2×work). TC-02 establishes the zero-visit baseline confirming the `Ready` element is initially active. TC-03 is derived from the visitor dispatch mechanism: sending "work" to the `Ready` element must produce no change because the `Ready` element does not accept work visits — this directly tests the `holds_alternative<Busy>` dispatch guard. TC-04 and TC-05 verify each element-switching visit atomically. TC-06 sends N=5 work visits to the `Busy` element to confirm the element's accumulation is unbounded. TC-07 issues a visit string that matches no element's accept logic to confirm the engine handles unrecognised visitors gracefully.

## Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Visitor Pattern baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace visitor_pattern {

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

    }  // namespace visitor_pattern

    int main() {
        using namespace visitor_pattern;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[VISITOR_PATTERN] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Visitor Pattern example: Scenario 1.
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

        std::cout << "Visitor Pattern | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Visitor Pattern example: Scenario 2.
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

        std::cout << "Visitor Pattern | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Visitor Pattern example: Scenario 3.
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

        std::cout << "Visitor Pattern | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Visitor Pattern example: Scenario 4.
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

        std::cout << "Visitor Pattern | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Visitor Pattern example: Scenario 5.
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

        std::cout << "Visitor Pattern | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## Test Plan

## Overview
Demonstrates the Visitor pattern using an `Engine` struct that accepts string operation commands as "visits", dispatching behaviour based on the current `std::variant<Ready, Busy>` mode and counting the number of "work" visits accepted while in the `Busy` state.

## Unit Under Test
- **File:** `visitor-pattern.cpp`
- **Pattern:** Visitor
- **Key Types/Functions:** `Engine`, `Ready`, `Busy`, `Mode`, `Engine::apply`

## Test Cases

### TC-01: Canonical start-work-work-stop visit sequence produces handled=2
- **Given:** A default-constructed `Engine` (mode=Ready, handled=0)
- **When:** `apply` is called (visited) with `{"start", "work", "work", "stop"}`
- **Then:** `engine.handled == 2` and mode is `Ready`

### TC-02: Engine starts in Ready state with handled=0
- **Given:** A freshly constructed `Engine`
- **When:** No visits are made
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is true and `engine.handled == 0`

### TC-03: A "work" visitor is rejected (not counted) when the engine is in Ready state
- **Given:** An `Engine` in `Ready` state
- **When:** `apply("work")` is called
- **Then:** `engine.handled` stays 0 because the mode guard rejects the visit

### TC-04: A "start" visit transitions the element to Busy state
- **Given:** An `Engine` in `Ready` state
- **When:** `apply("start")` is called
- **Then:** `std::holds_alternative<Busy>(engine.mode)` is true

### TC-05: A "stop" visit transitions the element back to Ready state
- **Given:** An `Engine` in `Busy` state
- **When:** `apply("stop")` is called
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is true

### TC-06: Multiple "work" visits while in Busy state accumulate handled count
- **Given:** An `Engine` after `apply("start")`
- **When:** `apply("work")` is called 4 times
- **Then:** `engine.handled == 4`

### TC-07: An unknown visit type is not dispatched and has no observable effect
- **Given:** An `Engine` in `Busy` state with `handled == 1`
- **When:** `apply("inspect")` is called
- **Then:** Mode remains `Busy` and `handled` remains 1

### TC-08: Printed output matches expected visitor tag and count
- **Given:** The standard `main()` sequence executes
- **When:** The program runs to completion
- **Then:** stdout contains exactly `[VISITOR_PATTERN] handled=2`

## Edge Cases
- Visiting with "start" when already Busy does not count as a "work" visit
- Visiting with "stop" when already Ready is a no-op
- Empty string visitor `""` does not match any visit handler
- Visiting with "work" immediately after "stop" does not increment handled (mode is Ready)

## Expected Outputs / Assertions
- `engine.handled == 2` after the canonical four-visit sequence
- `std::holds_alternative<Ready>(engine.mode)` is true after final "stop" visit
- stdout line: `[VISITOR_PATTERN] handled=2\n`
- `engine.handled == 0` immediately after construction
