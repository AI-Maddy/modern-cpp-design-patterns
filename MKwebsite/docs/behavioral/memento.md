# Memento

## Pattern Analysis & Test Strategy

### What This Pattern Does
The Memento pattern is demonstrated by an `Engine` struct whose `std::variant<Ready, Busy>` mode acts as the internal state that can be captured (as a `Ready` or `Busy` value) and restored. Each call to `Engine::apply` modifies the current state: "start" saves the transition to `Busy`, "stop" restores the `Ready` state, and "work" (while `Busy`) increments `handled` as the observable side-effect of operating in the saved state. The pattern's essence — capturing and restoring object state without exposing its representation — is embodied in how the variant holds and replaces the active state type.

### What to Test & How
- Verify the canonical sequence `{start, work, work, stop}` correctly captures the `Busy` state, accumulates `handled == 2`, and then restores `Ready` — in-process field inspection.
- Verify the initial saved state: `Engine` constructed with no operations has `holds_alternative<Ready>` true and `handled == 0`.
- Verify that attempting to operate ("work") while in the `Ready` saved state does not alter `handled`.
- Verify each state-capture and state-restore operation in isolation: "start" saves `Busy`; "stop" restores `Ready`.
- Verify that repeated "work" operations while in the `Busy` saved state accumulate `handled` correctly to N.
- Verify that an unrecognised string leaves the saved state and `handled` unchanged.
- Capture stdout and assert the expected line from `main()`.

### How the Test Cases Were Developed
TC-01 exercises the full capture-operate-restore cycle present in `main()`: the state is captured as `Busy`, two work operations are applied, and `Ready` is restored. TC-02 validates the state at construction — the zero-operation baseline before any memento transitions occur. TC-03 directly targets the `holds_alternative<Busy>` guard: supplying "work" while in the `Ready` saved state must leave `handled` unchanged, confirming the guard correctly rejects operations in the wrong saved context. TC-04 and TC-05 test each memento transition atomically so a broken save (Ready→Busy) or restore (Busy→Ready) is isolated. TC-06 probes accumulation depth beyond the canonical 2 to verify the `handled` increment is not bounded. TC-07 passes an unknown string to confirm no memento transition is triggered inadvertently.

## Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Memento Pattern baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace memento_pattern {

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

    }  // namespace memento_pattern

    int main() {
        using namespace memento_pattern;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[MEMENTO_PATTERN] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Memento Pattern example: Scenario 1.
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

        std::cout << "Memento Pattern | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Memento Pattern example: Scenario 2.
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

        std::cout << "Memento Pattern | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Memento Pattern example: Scenario 3.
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

        std::cout << "Memento Pattern | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Memento Pattern example: Scenario 4.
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

        std::cout << "Memento Pattern | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Memento Pattern example: Scenario 5.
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

        std::cout << "Memento Pattern | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## Test Plan

## Overview
Demonstrates the Memento pattern using an `Engine` struct that captures and restores state via a `std::variant<Ready, Busy>` mode, applying string operation commands and incrementing a `handled` counter only for "work" commands received while the engine is in the `Busy` state.

## Unit Under Test
- **File:** `memento-pattern.cpp`
- **Pattern:** Memento
- **Key Types/Functions:** `Engine`, `Ready`, `Busy`, `Mode`, `Engine::apply`

## Test Cases

### TC-01: Canonical start-work-work-stop sequence produces handled=2
- **Given:** A default-constructed `Engine` (mode=Ready, handled=0)
- **When:** `apply` is called with `{"start", "work", "work", "stop"}`
- **Then:** `engine.handled == 2` and mode is `Ready`

### TC-02: Engine starts in Ready state with handled=0
- **Given:** A freshly constructed `Engine`
- **When:** No operations are applied
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is true and `engine.handled == 0`

### TC-03: Snapshot of initial state: mode=Ready, handled=0
- **Given:** A new `Engine` before any `apply` calls
- **When:** The state fields are read
- **Then:** `mode` holds `Ready{}` and `handled` is 0 — this represents the initial memento

### TC-04: After "start", a state snapshot would capture mode=Busy
- **Given:** An `Engine` after `apply("start")`
- **When:** The mode field is read
- **Then:** `std::holds_alternative<Busy>(engine.mode)` is true

### TC-05: After "stop", state reverts to Ready (simulating a restore)
- **Given:** An `Engine` in `Busy` state after `apply("start")`
- **When:** `apply("stop")` is called
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is true, simulating state restoration

### TC-06: "work" before "start" does not change handled (invalid state for mementos)
- **Given:** An `Engine` in `Ready` state
- **When:** `apply("work")` is called
- **Then:** `engine.handled` stays 0

### TC-07: Multiple "work" commands in Busy state accumulate handled count
- **Given:** An `Engine` after `apply("start")`
- **When:** `apply("work")` is called 5 times
- **Then:** `engine.handled == 5`

### TC-08: Printed output matches expected memento tag and count
- **Given:** The standard `main()` sequence executes
- **When:** The program runs to completion
- **Then:** stdout contains exactly `[MEMENTO_PATTERN] handled=2`

## Edge Cases
- Restoring state (applying "stop") after no "work" ops gives handled=0
- Double "start" does not increment handled because "start" is not a "work" op
- Unknown ops are silently discarded and do not alter the memento-relevant fields
- The Mode variant cleanly alternates between Ready and Busy; no third state exists

## Expected Outputs / Assertions
- `engine.handled == 2` after the canonical four-operation sequence
- `std::holds_alternative<Ready>(engine.mode)` is true after final "stop"
- stdout line: `[MEMENTO_PATTERN] handled=2\n`
- `engine.handled == 0` immediately after construction
