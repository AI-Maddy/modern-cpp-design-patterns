# Copy And Swap Idiom

## Pattern Analysis & Test Strategy

### What This Pattern Does
The Copy-and-Swap idiom implements exception-safe copy assignment by constructing a temporary copy, then using `std::swap` to exchange the internals of `*this` with the copy, so any allocation failure leaves the original object unchanged. In this file, `Engine` holds a `std::variant<Ready, Busy>` named `mode` and an integer `handled`; `Engine::apply` receives a `std::string_view` command and transitions mode or increments `handled` based on the current variant alternative and the command string.

### What to Test & How
- Verify that `"start"` stores `Busy{}` in `engine.mode` (inspect variant alternative after `apply`).
- Verify that `"work"` increments `engine.handled` only when `holds_alternative<Busy>(mode)` is true (in-process state inspection).
- Verify that `"stop"` stores `Ready{}` in `engine.mode` and leaves `handled` unchanged.
- Verify that unknown operations leave both `mode` and `handled` unchanged (no crash, no state change).
- Capture stdout and assert the exact output line `[COPY_AND_SWAP_IDIOM] handled=2` after the canonical four-operation sequence.
- Test boundary: `"work"` applied with zero preceding `"start"` must leave `handled == 0`.

### How the Test Cases Were Developed
TC-01 maps directly to the program's primary execution path — the canonical four-operation sequence used in `main`. TC-02 and TC-05 cover the guard condition `holds_alternative<Busy>` by isolating the `"work"` command before and after `"stop"`, ensuring the counter branch is not entered incorrectly. TC-03 and TC-04 exercise repeated transitions to confirm idempotent reassignment of the variant alternative. TC-06 provides a negative-path check for the `apply` fall-through, confirming that unrecognised commands do not corrupt state.

## Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Copy And Swap Idiom baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace copy_and_swap_idiom {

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

    }  // namespace copy_and_swap_idiom

    int main() {
        using namespace copy_and_swap_idiom;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[COPY_AND_SWAP_IDIOM] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Copy And Swap Idiom example: Scenario 1.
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

        std::cout << "Copy And Swap Idiom | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Copy And Swap Idiom example: Scenario 2.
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

        std::cout << "Copy And Swap Idiom | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Copy And Swap Idiom example: Scenario 3.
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

        std::cout << "Copy And Swap Idiom | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Copy And Swap Idiom example: Scenario 4.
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

        std::cout << "Copy And Swap Idiom | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Copy And Swap Idiom example: Scenario 5.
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

        std::cout << "Copy And Swap Idiom | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## Test Plan

## Overview
Demonstrates the Copy-and-Swap idiom using an `Engine` state machine that transitions between `Ready` and `Busy` modes via string commands, incrementing a counter only while in the `Busy` state and receiving a `"work"` operation.

## Unit Under Test
- **File:** `copy-and-swap-idiom.cpp`
- **Pattern:** Copy and Swap Idiom
- **Key Types/Functions:** `Engine`, `Engine::apply`, `Ready`, `Busy`, `Mode`

## Test Cases

### TC-01: Normal start-work-stop sequence produces correct handled count
- **Given:** A default-constructed `Engine` with `mode = Ready{}` and `handled = 0`
- **When:** Operations `{"start", "work", "work", "stop"}` are applied in order
- **Then:** `engine.handled` equals `2` and the output contains `handled=2`

### TC-02: Work before start does not increment counter
- **Given:** A default-constructed `Engine` in `Ready` state
- **When:** `"work"` is applied without a prior `"start"`
- **Then:** `engine.handled` remains `0` because the guard `holds_alternative<Busy>(mode)` is false

### TC-03: Stop while already in Ready state is a no-op
- **Given:** A default-constructed `Engine` in `Ready` state
- **When:** `"stop"` is applied
- **Then:** `engine.mode` remains `Ready{}` and `engine.handled` remains `0`

### TC-04: Multiple start calls do not multiply the counter
- **Given:** A default-constructed `Engine`
- **When:** `{"start", "start", "work"}` are applied
- **Then:** `engine.handled` equals `1`; repeated `"start"` simply reassigns `Busy` without side-effects

### TC-05: Start, stop, then work leaves handled unchanged
- **Given:** A default-constructed `Engine`
- **When:** `{"start", "stop", "work"}` are applied
- **Then:** `engine.handled` equals `0` because `"work"` is applied after the engine returned to `Ready`

### TC-06: Unknown/unrecognised operation is silently ignored
- **Given:** A `Busy`-state `Engine` (after `"start"`)
- **When:** `"unknown_op"` is applied
- **Then:** `engine.mode` remains `Busy{}` and `engine.handled` is unchanged; no crash or exception

## Edge Cases
- Applying an empty string `""` as the operation
- Applying `"work"` exactly on the boundary between `"start"` and `"stop"` in a long sequence
- Constructing `Engine` and immediately reading `handled` without any operations
- Very long sequences of alternating `"start"` / `"stop"` without `"work"` — counter must stay at `0`

## Expected Outputs / Assertions
- `[COPY_AND_SWAP_IDIOM] handled=2` printed to `stdout` for the canonical `{"start","work","work","stop"}` sequence
- `engine.handled == 2` after the four-operation sequence
- `engine.handled == 0` when no `"work"` is issued while `Busy`
- `std::holds_alternative<Ready>(engine.mode)` is `true` after construction and after `"stop"`
- `std::holds_alternative<Busy>(engine.mode)` is `true` after `"start"`
