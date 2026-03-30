# Rule of Five Idiom

## Pattern Analysis & Test Strategy

### What This Pattern Does
The Rule of Five states that if a class defines any one of destructor, copy constructor, copy assignment, move constructor, or move assignment, it should explicitly define all five to ensure correct resource management. In this file, the `Engine` class holds a `std::variant<Ready, Busy>` mode and an `int handled` counter; `Engine::apply` dispatches string commands to transition mode and count work. TC-06 specifically exercises copy construction — verifying that `Engine b = a` produces a deep-copy with identical `mode` and `handled` values — which is the key Rule-of-Five concern.

### What to Test & How
- Verify `"start"` sets `std::holds_alternative<Busy>(engine.mode)` to `true` (in-process state inspection).
- Verify `"stop"` restores `std::holds_alternative<Ready>(engine.mode)` to `true` (in-process state inspection).
- Verify `"work"` increments `engine.handled` only when mode is `Busy` (guard-condition unit test).
- Capture stdout and assert `[RULE_OF_FIVE_IDIOM] handled=2` after the canonical four-operation sequence.
- Test copy construction: `Engine b = a` must produce an independent object with the same `mode` and `handled` values.
- Test that unknown commands leave mode and counter unchanged (negative-path test).

### How the Test Cases Were Developed
TC-01 maps to the canonical execution path. TC-02 and TC-03 test the `holds_alternative<Busy>` guard from both the false branch (no `"start"`) and the true-then-false path. TC-04 and TC-05 independently verify the two state transitions. TC-06 is the most Rule-of-Five-specific case, testing copy construction value semantics including that `a` remains unchanged after `b = a`.

## Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Rule Of Five Idiom baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace rule_of_five_idiom {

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

    }  // namespace rule_of_five_idiom

    int main() {
        using namespace rule_of_five_idiom;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[RULE_OF_FIVE_IDIOM] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Rule Of Five Idiom example: Scenario 1.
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

        std::cout << "Rule Of Five Idiom | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Rule Of Five Idiom example: Scenario 2.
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

        std::cout << "Rule Of Five Idiom | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Rule Of Five Idiom example: Scenario 3.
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

        std::cout << "Rule Of Five Idiom | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Rule Of Five Idiom example: Scenario 4.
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

        std::cout << "Rule Of Five Idiom | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Rule Of Five Idiom example: Scenario 5.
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

        std::cout << "Rule Of Five Idiom | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## Test Plan

## Overview
Demonstrates the Rule of Five idiom using an `Engine` state machine with `Ready`/`Busy` variant modes; the engine counts `"work"` operations only when in `Busy` state, illustrating proper resource management semantics that the Rule of Five addresses.

## Unit Under Test
- **File:** `rule-of-five-idiom.cpp`
- **Pattern:** Rule of Five Idiom
- **Key Types/Functions:** `Engine`, `Engine::apply`, `Ready`, `Busy`, `Mode`

## Test Cases

### TC-01: Canonical four-op sequence yields handled=2
- **Given:** Default `Engine` (`mode=Ready{}`, `handled=0`)
- **When:** `{"start", "work", "work", "stop"}` applied
- **Then:** `engine.handled == 2`; stdout contains `[RULE_OF_FIVE_IDIOM] handled=2`

### TC-02: Counter not incremented in Ready state
- **Given:** `Engine` in `Ready` state
- **When:** `"work"` applied
- **Then:** `engine.handled == 0`

### TC-03: "start" sets Busy mode
- **Given:** Engine in `Ready`
- **When:** `"start"` applied
- **Then:** `std::holds_alternative<Busy>(engine.mode) == true`

### TC-04: "stop" restores Ready mode
- **Given:** Engine in `Busy`
- **When:** `"stop"` applied
- **Then:** `std::holds_alternative<Ready>(engine.mode) == true`

### TC-05: Unknown command has no effect
- **Given:** Engine in `Busy`, `handled=1`
- **When:** `"release"` applied
- **Then:** State and counter unchanged

### TC-06: Copying an Engine preserves its state (value semantics)
- **Given:** `Engine a` with `mode=Busy{}` and `handled=2`
- **When:** `Engine b = a` (copy construction)
- **Then:** `b.mode == Busy{}` and `b.handled == 2`; `a` unchanged

## Edge Cases
- Move construction: `Engine c = std::move(a)` — `c` gets `a`'s state; `a` in valid but unspecified state
- Copy assignment after mutation: assign `a = b` after modifying `a` — `a`'s state replaced by `b`'s
- Self-assignment `a = a`: well-defined; state unchanged
- Destruction of a `Busy` engine: mode variant destructor invoked; no resource leak

## Expected Outputs / Assertions
- stdout: `[RULE_OF_FIVE_IDIOM] handled=2`
- `engine.handled == 2` after canonical sequence
- `engine.handled == 0` when no `"work"` issued in `Busy` state
- `engine.mode` is `Ready{}` by default
- Copy of engine holds identical `mode` and `handled` values
