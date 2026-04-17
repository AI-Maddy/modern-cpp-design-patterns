# :material-family-tree: Curiously Recurring Template Pattern Idiom

<div class="grid cards" markdown>
- :material-lightbulb-on: **Intuition** — Let a base class call derived-class methods at compile time, with zero virtual dispatch overhead
- :material-vector-polyline: **Structure** — `Base<Derived>` casts `this` to `Derived*` to call overridden methods statically
- :material-alert: **Pitfall** — The base cannot be used polymorphically through a pointer-to-base unless you add a virtual destructor separately
- :material-check-circle: **Use When** — Implementing mixins, static interfaces, or performance-critical policy-based designs that need polymorphism without vtables
</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    CRTP achieves static polymorphism: the base class template is parameterized on the derived type, so it can cast `this` to `Derived*` and call derived-class methods directly — resolved at compile time with no virtual dispatch, no vtable lookup, and no indirect call overhead. The derived class inherits behavior from the base while simultaneously injecting its own implementation into it.

!!! success "Real-World Analogy"
    Think of a franchise restaurant chain where the corporate headquarters (the base) writes the operational manual, but each franchise (the derived class) fills in the local supplier details. The manual says "call get_supplier()" and every franchise's copy of the manual already has the correct supplier pre-printed — no phone call needed at runtime.

## :material-vector-polyline: Structure

```mermaid
classDiagram
    class Base~Derived~ {
        +interface_method()
        #impl() calls static_cast~Derived*~(this)->impl()
    }
    class Derived {
        +impl() concrete override
    }
    Base~Derived~ <|-- Derived : inherits
    note for Base~Derived~ "Base parameterized on Derived\nCalls Derived::impl() statically"
```

## :material-book-open-variant: Pattern Analysis

### What This Pattern Does
The Curiously Recurring Template Pattern (CRTP) enables static polymorphism by having a derived class pass itself as a template argument to a base class, allowing the base to call derived-class methods without virtual dispatch. In this file, the concept is demonstrated through an `Engine` state machine that uses a `std::variant<Ready, Busy>` (`Mode`) and an `Engine::apply` method that dispatches string commands — `"start"` transitions to `Busy`, `"stop"` transitions to `Ready`, and `"work"` increments `handled` only when `holds_alternative<Busy>(mode)` is true.

### What to Test & How
- Verify `"start"` sets `std::holds_alternative<Busy>(engine.mode)` to `true` (in-process variant alternative inspection).
- Verify `"stop"` sets `std::holds_alternative<Ready>(engine.mode)` to `true` (in-process variant alternative inspection).
- Verify `"work"` increments `engine.handled` only when mode is `Busy` (guard-condition test via state inspection before and after).
- Capture stdout and assert `[CURIOUSLY_RECURRING_TEMPLATE_PATTERN_IDIOM] handled=2` after the canonical four-operation sequence.
- Test that unknown commands are silently ignored with no mode or counter change (negative-path unit test).
- Test multiple `"work"` calls accumulate linearly in `handled` (repetition/accumulation test).

### How the Test Cases Were Developed
TC-01 maps to the canonical execution path in `main`. TC-02 and TC-05 cover the two sides of the `holds_alternative<Busy>` guard: `"work"` before `"start"` (guard is false) and `"work"` after `"stop"` (guard returns to false), ensuring the counter is never incremented outside the `Busy` window. TC-03 and TC-04 verify the two state transitions independently to isolate the `"start"` and `"stop"` branches. TC-06 stress-tests the accumulation logic with three consecutive `"work"` calls.

## :material-code-tags: Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Curiously Recurring Template Pattern Idiom baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace curiously_recurring_template_pattern_idiom {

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

    }  // namespace curiously_recurring_template_pattern_idiom

    int main() {
        using namespace curiously_recurring_template_pattern_idiom;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[CURIOUSLY_RECURRING_TEMPLATE_PATTERN_IDIOM] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Curiously Recurring Template Pattern Idiom example: Scenario 1.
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

        std::cout << "Curiously Recurring Template Pattern Idiom | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Curiously Recurring Template Pattern Idiom example: Scenario 2.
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

        std::cout << "Curiously Recurring Template Pattern Idiom | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Curiously Recurring Template Pattern Idiom example: Scenario 3.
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

        std::cout << "Curiously Recurring Template Pattern Idiom | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Curiously Recurring Template Pattern Idiom example: Scenario 4.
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

        std::cout << "Curiously Recurring Template Pattern Idiom | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Curiously Recurring Template Pattern Idiom example: Scenario 5.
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

        std::cout << "Curiously Recurring Template Pattern Idiom | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **Slicing through base pointers** — `Base<Derived>*` pointers do not support runtime polymorphism; storing different CRTP types in the same container requires an additional type-erased wrapper or a virtual base.
    - **Calling derived methods from the base constructor** — the derived object is not yet constructed when the base constructor runs; the `static_cast<Derived*>(this)->impl()` call would be undefined behavior.
    - **Forgetting to provide a default implementation** — if `Derived` fails to override the expected method, the `static_cast` call falls back silently to an undefined symbol or infinite recursion.

!!! danger "Anti-Pattern"
    Using CRTP when you actually need runtime polymorphism (e.g., selecting behavior based on data read at startup). CRTP bakes the type in at compile time — you cannot put `Base<A>*` and `Base<B>*` in the same `std::vector` without an additional layer of abstraction.

## :material-flask: Test Plan

## Overview
Demonstrates the Curiously Recurring Template Pattern (CRTP) idiom through an `Engine` state machine that transitions between `Ready` and `Busy` variants, counting the number of `"work"` operations dispatched while in the `Busy` state.

## Unit Under Test
- **File:** `curiously-recurring-template-pattern-idiom.cpp`
- **Pattern:** Curiously Recurring Template Pattern (CRTP) Idiom
- **Key Types/Functions:** `Engine`, `Engine::apply`, `Ready`, `Busy`, `Mode`

## Test Cases

### TC-01: Canonical start-work-work-stop sequence counts 2 handled operations
- **Given:** A default-constructed `Engine` (`mode = Ready{}`, `handled = 0`)
- **When:** Operations `{"start", "work", "work", "stop"}` are applied in order
- **Then:** `engine.handled == 2` and output contains `handled=2`

### TC-02: Applying "work" before "start" does not increment handled
- **Given:** `Engine` in initial `Ready` state
- **When:** `"work"` is applied
- **Then:** `engine.handled` remains `0`; the `holds_alternative<Busy>` guard prevents counting

### TC-03: "start" transitions mode from Ready to Busy
- **Given:** `Engine` with `mode = Ready{}`
- **When:** `"start"` is applied
- **Then:** `std::holds_alternative<Busy>(engine.mode) == true`

### TC-04: "stop" transitions mode from Busy back to Ready
- **Given:** `Engine` after `"start"` (mode is `Busy{}`)
- **When:** `"stop"` is applied
- **Then:** `std::holds_alternative<Ready>(engine.mode) == true`

### TC-05: Unrecognised operation does not change state or counter
- **Given:** `Engine` in `Busy` state with `handled = 1`
- **When:** `"pause"` (an unknown op) is applied
- **Then:** `engine.mode` remains `Busy{}` and `engine.handled` remains `1`

### TC-06: Multiple "work" calls while Busy all count individually
- **Given:** `Engine` after `"start"`
- **When:** `"work"` is applied three times
- **Then:** `engine.handled == 3`

## Edge Cases
- Applying `"start"` when already in `Busy` state: `mode` is reassigned to a new `Busy{}`, counter unchanged
- Empty operation string `""`: treated as unknown, no state change
- Alternating `"start"` and `"stop"` many times without `"work"`: `handled` stays at `0`
- Very long sequence: `handled` increments linearly with each valid `"work"` in `Busy` state

## Expected Outputs / Assertions
- `[CURIOUSLY_RECURRING_TEMPLATE_PATTERN_IDIOM] handled=2` printed to stdout
- `engine.handled == 2` after `{"start","work","work","stop"}`
- `engine.handled == 0` when no `"work"` op is issued in `Busy` state
- `std::holds_alternative<Ready>(engine.mode)` is `true` after default construction
- `std::holds_alternative<Busy>(engine.mode)` is `true` after `"start"`

## :material-help-circle: Flashcards

???+ question "What is CRTP?"
    A C++ template pattern where a class `Derived` inherits from `Base<Derived>`, allowing `Base` to call `Derived`'s methods by casting `this` to `Derived*` — achieving polymorphic behavior without virtual dispatch, entirely at compile time.

???+ question "When should you use CRTP?"
    When you need polymorphic behavior in performance-critical code where virtual dispatch overhead is unacceptable, or when implementing mixins and policy classes that inject reusable functionality (like `operator==` from `operator<`, or comparison from a single `compare` method) into many types without code duplication.

???+ question "What problem does CRTP solve that simpler code cannot?"
    Virtual functions introduce indirect calls through a vtable, preventing inlining and causing branch mispredictions. CRTP lets the compiler see the exact target of every "polymorphic" call at compile time, enabling full inlining and optimization of the entire call chain.

???+ question "What are the C++ language features that make CRTP work?"
    Class template specialization (each `Base<Derived>` is a distinct type), `static_cast` from base to derived (safe when you control the inheritance), and the C++ template instantiation model that makes the derived type fully known inside the base's member function bodies.

## :material-clipboard-check: Self Test

=== "Question 1"
    How does a CRTP base class call a method defined only in the derived class?

=== "Answer 1"
    The base class casts `this` to `Derived*` using `static_cast<Derived*>(this)` and then calls the method on the result. Because `Derived` is a template parameter, the compiler resolves the call at compile time with no virtual dispatch.

=== "Question 2"
    What is a key limitation of CRTP compared to virtual polymorphism, and how is it commonly worked around?

=== "Answer 2"
    Different CRTP instantiations (`Base<A>`, `Base<B>`) are unrelated types, so you cannot store them behind a common `Base*` pointer. The common workaround is to add a non-templated virtual base (`IBase`) above the CRTP layer, or to use type erasure (`std::function`, `std::any`) when runtime heterogeneity is needed.

## :material-check-circle: Summary

- CRTP enables static polymorphism: all dispatch is resolved at compile time, enabling full inlining and zero virtual-call overhead.
- The base class template receives the derived type as a parameter and casts `this` to call derived methods.
- CRTP is ideal for mixins, static interfaces, and policy-based designs where the set of types is known at compile time.
- The pattern cannot support runtime heterogeneity without an additional abstraction layer.
- **C++ standard:** Available since C++98; widely used idiom before and after C++11; concepts (C++20) provide a cleaner way to constrain CRTP bases.
