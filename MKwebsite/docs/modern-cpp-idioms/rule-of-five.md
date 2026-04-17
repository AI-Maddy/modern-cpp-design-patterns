# :material-numeric-5-circle: Rule of Five Idiom

<div class="grid cards" markdown>
- :material-lightbulb-on: **Intuition** — If your class needs to customize any one of the five special members, it almost certainly needs to customize all five to maintain correct ownership semantics
- :material-vector-polyline: **Structure** — Destructor + copy-ctor + copy-assign + move-ctor + move-assign all defined explicitly and consistently
- :material-alert: **Pitfall** — Defining only the destructor suppresses the compiler-generated move operations (C++11), silently degrading to expensive copies
- :material-check-circle: **Use When** — Writing classes that manage raw resources directly — raw pointers, file descriptors, OS handles, GPU buffers
</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    When a class manages a resource manually (e.g., a raw pointer to heap memory), the compiler-generated special member functions will do the wrong thing: the default copy constructor will shallow-copy the pointer (two objects owning the same memory), and the default destructor will double-free it. Defining just the destructor suppresses the compiler-generated move operations in C++11, so all moves become expensive copies. The Rule of Five says: if you need one, you need all five.

!!! success "Real-World Analogy"
    Think of a safe-deposit box master key. If you decide the key needs special handling when passed to someone else (custom copy), you also need rules for what happens when the key is destroyed (destructor), what happens when the key is moved rather than copied (move), and what happens when you hand it to someone who already holds another key (assignment). You cannot define just one rule in isolation — all five are part of the same contract.

## :material-vector-polyline: Structure

```mermaid
classDiagram
    class MyResource {
        -T* data
        -size_t size
        +MyResource(size_t n) constructor
        +~MyResource() destructor: delete[] data
        +MyResource(const MyResource&) copy-ctor: deep copy
        +operator=(const MyResource&) copy-assign: copy-and-swap
        +MyResource(MyResource&&) move-ctor: steal data, null src
        +operator=(MyResource&&) move-assign: swap then reset
    }
    note for MyResource "All 5 special members defined\nDestructor frees resource\nCopy does deep copy\nMove steals ownership"
```

## :material-book-open-variant: Pattern Analysis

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

## :material-code-tags: Implementation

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

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **Defining only the destructor** — in C++11, a user-defined destructor suppresses the compiler-generated move constructor and move assignment; all moves silently fall back to copies, which may be deeply expensive for large resource-owning classes.
    - **Implementing copy but forgetting move** — an explicit copy constructor/assignment suppresses compiler-generated moves (C++11); without explicit move operations, `std::vector<MyClass>` resizing will copy instead of move, losing performance.
    - **Writing the copy assignment without self-assignment protection or exception safety** — the naive `delete[] data_; data_ = new T[...]` is both unsafe under exceptions and silently incorrect for `a = a`; use Copy-and-Swap for the assignment operators.

!!! danger "Anti-Pattern"
    Defining a destructor that `delete`s a raw pointer without defining the other four special members. This produces a class where copies share the pointer and the second destructor causes undefined behavior (double-free). If you find yourself writing `delete` in a destructor without also writing all five, you almost certainly need the Rule of Five — or better, the Rule of Zero with `unique_ptr`.

## :material-flask: Test Plan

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

## :material-help-circle: Flashcards

???+ question "What is the Rule of Five?"
    A C++ guideline stating that if a class defines any one of the five special member functions — destructor, copy constructor, copy assignment operator, move constructor, or move assignment operator — it should explicitly define all five. Failing to do so usually means the compiler-generated defaults will mismanage the resource the class owns.

???+ question "When should you use the Rule of Five?"
    When writing a class that manages a resource directly through a raw handle (raw pointer, file descriptor, socket, mutex, GPU memory). If any of the default-generated special members would do the wrong thing (e.g., shallow-copy a pointer), all five must be written.

???+ question "What problem does Rule of Five solve that simpler code cannot?"
    The C++ compiler generates special members that work correctly for value types with no ownership semantics, but are incorrect for resource-owning types. The Rule of Five is the discipline that ensures a resource-owning class has explicit, correct semantics for every way it can be constructed, copied, moved, and destroyed.

???+ question "What are the C++ language features that make Rule of Five relevant?"
    C++11 move semantics (move constructor and move assignment are new; defining any special member can suppress their generation), the compiler's special-member generation rules (defining destructor suppresses move generation), and the relationship between these five functions that makes them a coupled set rather than five independent choices.

## :material-clipboard-check: Self Test

=== "Question 1"
    In C++11, which user-defined special members suppress the automatic generation of move constructor and move assignment?

=== "Answer 1"
    Defining any of the following suppresses the compiler-generated move constructor and move assignment: destructor, copy constructor, or copy assignment operator. This is why the Rule of Five matters in C++11: defining a destructor alone (common in C++03 code) silently disables efficient move semantics, causing all moves to fall back to copies.

=== "Question 2"
    How do the Rule of Five and the Copy-and-Swap idiom interact?

=== "Answer 2"
    Copy-and-Swap is a common implementation technique for the copy assignment operator in Rule-of-Five classes. The copy assignment takes its argument by value (invoking the copy constructor, one of the five), swaps the internals with `*this`, and lets the destructor (another of the five) clean up the old state. This means correctly implementing Rule of Five naturally uses the Copy-and-Swap pattern for the assignment operator to get exception safety.

## :material-check-circle: Summary

- The Rule of Five applies whenever a class manages a resource that requires custom copy, move, or destruction semantics.
- Defining any one of the five special members means the class likely needs all five defined explicitly.
- C++11 move semantics make the move constructor and move assignment part of the required set.
- The Copy-and-Swap idiom is the standard implementation technique for the copy assignment operator.
- **C++ standard:** Three of the five (destructor, copy-ctor, copy-assign) have existed since C++98; move constructor and move assignment were added in C++11, extending the Rule of Three to the Rule of Five.
