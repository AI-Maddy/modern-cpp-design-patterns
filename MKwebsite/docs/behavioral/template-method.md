# Template Method

## Pattern Analysis & Test Strategy

### What This Pattern Does
The Template Method pattern is demonstrated by `Engine::apply`, which defines a fixed algorithmic skeleton: (1) check the current mode via `holds_alternative`, (2) conditionally update the mode if the operation is "start" or "stop", and (3) conditionally increment `handled` if the operation is "work" and the mode is `Busy`. This fixed sequence of steps is invariant; only the concrete logic of each step varies based on the string argument passed in, making the skeleton the "template" and the per-operation behaviour the "hook" that overrides specific steps.

### What to Test & How
- Verify the complete template execution for the sequence `{start, work, work, stop}` produces `handled == 2` and mode `Ready` — in-process field inspection.
- Verify the template's initial preconditions: `holds_alternative<Ready>` true and `handled == 0` after construction.
- Verify the mode-check step correctly filters "work" in step 1 when mode is Ready — `handled` stays 0.
- Verify the mode-update step for "start" (Ready → Busy) and "stop" (Busy → Ready) in isolation.
- Verify the increment step for N "work" calls accumulates `handled` to N in Busy mode.
- Verify that an unrecognised string leaves all three template steps with no effect.
- Capture stdout and assert the exact expected output line.

### How the Test Cases Were Developed
TC-01 runs the entire template skeleton with all three hook variants from `main()`. TC-02 establishes the state before any template invocations, confirming the precondition. TC-03 exercises the mode-check step (step 1) by passing "work" when the check will fail — this tests the guard that makes the increment step conditional. TC-04 and TC-05 verify steps 1+2 for each mode-switching operation in atomic form, isolating the template's update step. TC-06 pushes the increment step (step 3) to N=5 to confirm it is not bounded to 2. TC-07 confirms that all three steps collectively produce no side effects when the operation does not match any hook.

## Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Template Method Pattern baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace template_method_pattern {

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

    }  // namespace template_method_pattern

    int main() {
        using namespace template_method_pattern;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[TEMPLATE_METHOD_PATTERN] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Template Method Pattern example: Scenario 1.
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

        std::cout << "Template Method Pattern | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Template Method Pattern example: Scenario 2.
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

        std::cout << "Template Method Pattern | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Template Method Pattern example: Scenario 3.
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

        std::cout << "Template Method Pattern | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Template Method Pattern example: Scenario 4.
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

        std::cout << "Template Method Pattern | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Template Method Pattern example: Scenario 5.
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

        std::cout << "Template Method Pattern | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## Test Plan

## Overview
Demonstrates the Template Method pattern using an `Engine` struct that defines a fixed sequence of steps in `apply` (check mode, conditionally update mode, conditionally increment handled), with the specific step logic varying based on the operation string passed to the method.

## Unit Under Test
- **File:** `template-method-pattern.cpp`
- **Pattern:** Template Method
- **Key Types/Functions:** `Engine`, `Ready`, `Busy`, `Mode`, `Engine::apply`

## Test Cases

### TC-01: Canonical start-work-work-stop sequence produces handled=2
- **Given:** A default-constructed `Engine` (mode=Ready, handled=0)
- **When:** `apply` is called with `{"start", "work", "work", "stop"}`
- **Then:** `engine.handled == 2` and mode is `Ready`

### TC-02: Initial state is Ready with handled=0
- **Given:** A freshly constructed `Engine`
- **When:** State fields are read
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is true and `engine.handled == 0`

### TC-03: Template method step 1 (mode check) gates the work-counting step
- **Given:** An `Engine` in `Ready` state
- **When:** `apply("work")` is called
- **Then:** The mode check in step 3 prevents incrementing handled; `engine.handled == 0`

### TC-04: Template method step 2 (mode update) transitions to Busy on "start"
- **Given:** An `Engine` in `Ready` state
- **When:** `apply("start")` is called
- **Then:** `std::holds_alternative<Busy>(engine.mode)` is true

### TC-05: Template method step 2 transitions back to Ready on "stop"
- **Given:** An `Engine` in `Busy` state
- **When:** `apply("stop")` is called
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is true

### TC-06: Template method step 3 (work counting) increments handled only while Busy
- **Given:** An `Engine` after `apply("start")`
- **When:** `apply("work")` is called N times
- **Then:** `engine.handled == N`

### TC-07: Unknown operation passes through the template method without matching any step variant
- **Given:** An `Engine` in `Busy` state with `handled == 1`
- **When:** `apply("halt")` is called
- **Then:** Mode remains `Busy` and `handled` remains 1

### TC-08: Printed output matches expected template-method tag and count
- **Given:** The standard `main()` sequence executes
- **When:** The program runs to completion
- **Then:** stdout contains exactly `[TEMPLATE_METHOD_PATTERN] handled=2`

## Edge Cases
- The fixed sequence of steps in `apply` is: update mode → check if Busy and work → increment
- Calling "start" when already Busy executes step 2 (setting Busy again) but step 3 requires op=="work"
- Calling "stop" when already Ready sets mode to Ready again (harmless)
- Empty string `""` passes through all steps without matching any branch

## Expected Outputs / Assertions
- `engine.handled == 2` after the canonical four-operation sequence
- `std::holds_alternative<Ready>(engine.mode)` is true after final "stop"
- stdout line: `[TEMPLATE_METHOD_PATTERN] handled=2\n`
- `engine.handled == 0` immediately after construction
