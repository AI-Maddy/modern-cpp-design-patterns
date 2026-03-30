# Iterator

## Pattern Analysis & Test Strategy

### What This Pattern Does
The Iterator pattern is demonstrated by an `Engine` struct that uses an internal `std::array` of operation strings and iterates over them sequentially via `Engine::apply`, advancing through the collection element by element. The `std::variant<Ready, Busy>` mode serves as the context that changes as the iterator traverses the sequence, and `Engine::handled` accumulates a count of elements that satisfy the "work" predicate encountered during iteration while in `Busy` mode.

### What to Test & How
- Verify that iterating the complete sequence `{start, work, work, stop}` yields `handled == 2` and final mode `Ready` — inspect fields after all `apply` calls.
- Verify the pre-iteration state: `Engine` with nothing applied has `holds_alternative<Ready>` true and `handled == 0`.
- Verify the per-element guard: iterating a "work" element while in `Ready` mode (before "start") does not increment `handled`.
- Verify each individual element produces the expected mode transition when applied in isolation.
- Verify accumulation: iterating N "work" elements while in `Busy` mode gives `handled == N`.
- Verify iteration over unknown elements produces no side effect — mode and `handled` unchanged.
- Capture stdout and assert the expected line from `main()`.

### How the Test Cases Were Developed
TC-01 uses the standard four-element traversal from `main()` as the primary end-to-end case. TC-02 establishes the zero-iteration baseline, confirming the iterator's start state. TC-03 maps the guard condition `holds_alternative<Busy>` to the case where the "work" element is encountered before any mode-switching element has been iterated. TC-04 and TC-05 verify the two mode-transition elements individually so that failures in either transition path are immediately identifiable without the full sequence hiding them. TC-06 goes beyond the canonical two-work-element test to confirm unbounded accumulation. TC-07 uses an element not recognised by any branch to confirm the iterator handles exhaustive but unmatched traversal silently.

## Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Iterator Pattern baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace iterator_pattern {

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

    }  // namespace iterator_pattern

    int main() {
        using namespace iterator_pattern;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[ITERATOR_PATTERN] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Iterator Pattern example: Scenario 1.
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

        std::cout << "Iterator Pattern | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Iterator Pattern example: Scenario 2.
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

        std::cout << "Iterator Pattern | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Iterator Pattern example: Scenario 3.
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

        std::cout << "Iterator Pattern | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Iterator Pattern example: Scenario 4.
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

        std::cout << "Iterator Pattern | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Iterator Pattern example: Scenario 5.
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

        std::cout << "Iterator Pattern | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## Test Plan

## Overview
Demonstrates the Iterator pattern using an `Engine` struct that iterates over a sequence of string operations stored in a `std::array`, transitioning between `Ready` and `Busy` states and counting the number of "work" operations processed while in the `Busy` state.

## Unit Under Test
- **File:** `iterator-pattern.cpp`
- **Pattern:** Iterator
- **Key Types/Functions:** `Engine`, `Ready`, `Busy`, `Mode`, `Engine::apply`

## Test Cases

### TC-01: Canonical start-work-work-stop sequence produces handled=2
- **Given:** A default-constructed `Engine` (mode=Ready, handled=0)
- **When:** `apply` is called with `{"start", "work", "work", "stop"}`
- **Then:** `engine.handled == 2` and mode is `Ready`

### TC-02: Engine initialises in Ready state with zero handled count
- **Given:** A freshly constructed `Engine`
- **When:** No operations are applied
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is true and `engine.handled == 0`

### TC-03: Iterating only "work" operations without "start" yields handled=0
- **Given:** An `Engine` in `Ready` state
- **When:** A sequence of only "work" operations is iterated and applied
- **Then:** `engine.handled` remains 0

### TC-04: "start" causes mode to become Busy during iteration
- **Given:** An `Engine` in `Ready` state
- **When:** `apply("start")` is called as part of iterating the ops array
- **Then:** `std::holds_alternative<Busy>(engine.mode)` is true

### TC-05: "stop" causes mode to become Ready during iteration
- **Given:** An `Engine` in `Busy` state during an iteration pass
- **When:** `apply("stop")` is encountered during iteration
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is true

### TC-06: Iterating only "start" then multiple "work" ops counts all work items
- **Given:** An `Engine` and a sequence `{"start", "work", "work", "work"}`
- **When:** The sequence is iterated and each op applied
- **Then:** `engine.handled == 3`

### TC-07: Unknown operation encountered during iteration is skipped silently
- **Given:** An `Engine` in `Busy` state iterating a sequence
- **When:** An unknown token like "idle" is encountered
- **Then:** Mode and handled count are unchanged

### TC-08: Printed output matches expected tag and count
- **Given:** The standard `main()` sequence executes
- **When:** The program runs to completion
- **Then:** stdout contains exactly `[ITERATOR_PATTERN] handled=2`

## Edge Cases
- An empty ops array produces `handled == 0` and mode remains Ready
- An array containing only "start" produces `handled == 0` (no work ops follow)
- Repeated start/stop cycles within a single iteration correctly gate work counting
- The range-based for loop iterates all elements in the array order

## Expected Outputs / Assertions
- `engine.handled == 2` after the canonical four-operation sequence
- `std::holds_alternative<Ready>(engine.mode)` is true after final "stop"
- stdout line: `[ITERATOR_PATTERN] handled=2\n`
- `engine.handled == 0` immediately after construction
