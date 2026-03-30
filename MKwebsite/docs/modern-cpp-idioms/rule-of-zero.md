# Rule of Zero Idiom

## Pattern Analysis & Test Strategy

### What This Pattern Does
The Rule of Zero states that classes which do not manage resources should declare none of the five special member functions, relying entirely on the compiler-generated defaults. In this file, `Engine` holds a `std::variant<Ready, Busy>` mode and an `int handled` counter with no user-defined destructor, copy constructor, copy assignment, move constructor, or move assignment — demonstrating that compiler-generated operations correctly copy the variant state and the counter. `Engine::apply` is the sole behaviour method, dispatching `"start"`, `"stop"`, and `"work"` commands.

### What to Test & How
- Verify `"start"` sets `std::holds_alternative<Busy>(engine.mode)` to `true` (in-process state inspection).
- Verify `"stop"` sets `std::holds_alternative<Ready>(engine.mode)` to `true` (in-process state inspection).
- Verify `"work"` increments `engine.handled` only when mode is `Busy` (guard-condition unit test).
- Capture stdout and assert the exact string `[RULE_OF_ZERO_IDIOM] handled=2` after the canonical four-operation sequence.
- Test compiler-generated copy construction: `Engine copy = original` must produce a fully independent copy with identical `mode` and `handled`.
- Verify default construction initialises `engine.handled == 0` and `mode == Ready{}` without any user-defined constructor.

### How the Test Cases Were Developed
TC-01 maps to the canonical execution path. TC-02 tests the `holds_alternative<Busy>` guard with `"work"` before `"start"`. TC-03 and TC-04 independently verify the two state transitions. TC-05 verifies default construction state — a key Rule-of-Zero requirement that compiler-generated defaults are correct. TC-06 exercises the compiler-generated copy constructor by constructing a copy and inspecting its state.

## Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Rule Of Zero Idiom baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace rule_of_zero_idiom {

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

    }  // namespace rule_of_zero_idiom

    int main() {
        using namespace rule_of_zero_idiom;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[RULE_OF_ZERO_IDIOM] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Rule Of Zero Idiom example: Scenario 1.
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

        std::cout << "Rule Of Zero Idiom | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Rule Of Zero Idiom example: Scenario 2.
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

        std::cout << "Rule Of Zero Idiom | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Rule Of Zero Idiom example: Scenario 3.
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

        std::cout << "Rule Of Zero Idiom | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Rule Of Zero Idiom example: Scenario 4.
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

        std::cout << "Rule Of Zero Idiom | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Rule Of Zero Idiom example: Scenario 5.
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

        std::cout << "Rule Of Zero Idiom | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## Test Plan

## Overview
Demonstrates the Rule of Zero idiom using an `Engine` state machine whose `Ready`/`Busy` variant modes and `handled` counter are managed entirely by compiler-generated special member functions, requiring no user-defined destructor, copy, or move operations.

## Unit Under Test
- **File:** `rule-of-zero-idiom.cpp`
- **Pattern:** Rule of Zero Idiom
- **Key Types/Functions:** `Engine`, `Engine::apply`, `Ready`, `Busy`, `Mode`

## Test Cases

### TC-01: Canonical four-op sequence produces handled=2
- **Given:** Default `Engine` (`mode=Ready{}`, `handled=0`)
- **When:** `{"start", "work", "work", "stop"}` applied
- **Then:** `engine.handled == 2`; stdout contains `[RULE_OF_ZERO_IDIOM] handled=2`

### TC-02: "work" in Ready state does not increment counter
- **Given:** `Engine` in default `Ready` state
- **When:** `"work"` applied
- **Then:** `engine.handled == 0`

### TC-03: "start" transitions to Busy
- **Given:** Engine in `Ready`
- **When:** `"start"` applied
- **Then:** `std::holds_alternative<Busy>(engine.mode) == true`

### TC-04: "stop" transitions back to Ready
- **Given:** Engine in `Busy`
- **When:** `"stop"` applied
- **Then:** `std::holds_alternative<Ready>(engine.mode) == true`

### TC-05: Default construction initialises Engine correctly
- **Given:** `Engine engine;`
- **When:** State inspected immediately
- **Then:** `engine.handled == 0` and `std::holds_alternative<Ready>(engine.mode) == true`

### TC-06: Engine is copyable via compiler-generated copy constructor
- **Given:** `Engine original` with `mode=Busy{}` and `handled=3`
- **When:** `Engine copy = original`
- **Then:** `copy.mode` holds `Busy{}` and `copy.handled == 3`

## Edge Cases
- Self-assignment: `engine = engine` — compiler-generated copy assignment handles this correctly
- Move construction: `Engine moved = std::move(engine)` — moved-from engine is in valid but unspecified state
- Destruction after `"start"`: variant destructor cleans up `Busy{}` cleanly
- Zero operations applied: `engine.handled == 0` and mode is `Ready{}`

## Expected Outputs / Assertions
- stdout: `[RULE_OF_ZERO_IDIOM] handled=2`
- `engine.handled == 2` after canonical sequence
- `engine.handled == 0` after only `{"work"}` with no `"start"`
- Default `engine.mode` is `Ready{}`
- `engine.mode` is `Busy{}` after `"start"`
