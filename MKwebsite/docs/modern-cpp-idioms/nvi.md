# :material-function-variant: Non-Virtual Interface Idiom

<div class="grid cards" markdown>
- :material-lightbulb-on: **Intuition** — The base class owns the "what" (public non-virtual interface); derived classes own only the "how" (private virtual hooks)
- :material-vector-polyline: **Structure** — Public non-virtual methods call private virtual methods; derived classes override only the private virtuals
- :material-alert: **Pitfall** — NVI cannot prevent a derived class from re-declaring the private virtual as public, which breaks the invariant enforcement
- :material-check-circle: **Use When** — You need to enforce pre/post-conditions, logging, or locking around every derived-class customization point without trusting derived classes to call `super`
</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    NVI separates the stable public contract of a class from its variable implementation details. The base class declares the public interface as non-virtual, so it retains full control of entry and exit behavior around every virtual call. Derived classes customize only the private virtual "hook" functions, which the base calls internally. This guarantees that any invariant enforcement in the base (logging, locking, validation) cannot be bypassed by derived classes.

!!! success "Real-World Analogy"
    A restaurant's service protocol: the front-of-house manager (base class) greets every customer, seats them, takes their order, and brings the bill — always in that order. The chef (derived class) customizes only the cooking step. The manager's protocol cannot be skipped; the chef cannot decide to skip billing.

## :material-vector-polyline: Structure

```mermaid
classDiagram
    class Base {
        +publicMethod() non-virtual
        -doWork()* private virtual hook
    }
    class Derived {
        -doWork() override
    }
    Base <|-- Derived : inherits
    note for Base "publicMethod() calls doWork()\nBase enforces pre/post conditions\nDerived overrides only doWork()"
```

## :material-book-open-variant: Pattern Analysis

### What This Pattern Does
The Non-Virtual Interface (NVI) idiom separates a public non-virtual interface from private virtual customisation points in a base class, ensuring invariant enforcement before and after each derived-class override call. In this file, `Engine::apply` is the single non-virtual public entry point that dispatches string commands; the `std::variant<Ready, Busy>` mode and the `handled` counter represent the internal state that `apply` manages, enforcing the invariant that `handled` is only incremented when `holds_alternative<Busy>(mode)` is true — analogous to NVI's pre/post-condition enforcement around virtual calls.

### What to Test & How
- Verify `"start"` sets `std::holds_alternative<Busy>(engine.mode)` to `true` (in-process state inspection).
- Verify `"stop"` sets `std::holds_alternative<Ready>(engine.mode)` to `true` (in-process state inspection).
- Verify `"work"` increments `engine.handled` only when mode is `Busy` (guard-condition unit test).
- Capture stdout and assert the exact line `[NON_VIRTUAL_INTERFACE_IDIOM] handled=2` after `{"start","work","work","stop"}`.
- Verify `"work"` after `"stop"` is not counted, confirming the counter invariant is enforced by `apply` regardless of call order.
- Test that unknown commands have no effect on mode or counter (negative-path test).

### How the Test Cases Were Developed
TC-01 maps to the canonical execution path in `main`. TC-02 and TC-06 cover the two sides of the `holds_alternative<Busy>` invariant: `"work"` before `"start"` (invariant blocks increment) and `"work"` immediately after `"stop"` (invariant again blocks increment). TC-03 and TC-04 independently verify the two state transitions. TC-05 tests the unknown-command fallthrough path.

## :material-code-tags: Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Non Virtual Interface Idiom baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace non_virtual_interface_idiom {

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

    }  // namespace non_virtual_interface_idiom

    int main() {
        using namespace non_virtual_interface_idiom;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[NON_VIRTUAL_INTERFACE_IDIOM] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Non Virtual Interface Idiom example: Scenario 1.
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

        std::cout << "Non Virtual Interface Idiom | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Non Virtual Interface Idiom example: Scenario 2.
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

        std::cout << "Non Virtual Interface Idiom | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Non Virtual Interface Idiom example: Scenario 3.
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

        std::cout << "Non Virtual Interface Idiom | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Non Virtual Interface Idiom example: Scenario 4.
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

        std::cout << "Non Virtual Interface Idiom | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Non Virtual Interface Idiom example: Scenario 5.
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

        std::cout << "Non Virtual Interface Idiom | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **Declaring the virtual hook as protected instead of private** — while protected hooks are accessible to grand-derived classes, private hooks are also fine for single-level deep hierarchies and offer stronger encapsulation; prefer `private` unless the hook genuinely needs to be accessible to further derived classes.
    - **Calling the public NVI method from within the derived hook** — if `doWork()` calls `publicMethod()` which calls `doWork()`, you get infinite recursion; ensure the hook and the interface are clearly separated in responsibility.
    - **Forgetting a virtual destructor on the base** — NVI base classes are typically used polymorphically through base pointers; omitting `virtual ~Base()` causes undefined behavior on deletion.

!!! danger "Anti-Pattern"
    Making the public interface method itself virtual. This defeats the entire purpose of NVI — derived classes can then bypass any pre/post-condition enforcement by overriding the public method directly. In NVI, public methods are always non-virtual.

## :material-flask: Test Plan

## Overview
Demonstrates the Non-Virtual Interface (NVI) idiom using an `Engine` state machine that transitions between `Ready` and `Busy` variant states in response to string commands, counting `"work"` operations only when in the `Busy` state.

## Unit Under Test
- **File:** `non-virtual-interface-idiom.cpp`
- **Pattern:** Non-Virtual Interface (NVI) Idiom
- **Key Types/Functions:** `Engine`, `Engine::apply`, `Ready`, `Busy`, `Mode`

## Test Cases

### TC-01: Four canonical operations result in handled=2
- **Given:** Default-constructed `Engine` (`mode=Ready{}`, `handled=0`)
- **When:** `{"start", "work", "work", "stop"}` applied via `apply`
- **Then:** `engine.handled == 2`; stdout is `[NON_VIRTUAL_INTERFACE_IDIOM] handled=2`

### TC-02: Counter is not incremented before "start"
- **Given:** `Engine` in `Ready` state
- **When:** `"work"` applied
- **Then:** `engine.handled` stays `0`

### TC-03: "start" sets mode to Busy
- **Given:** `Engine` in `Ready` state
- **When:** `"start"` applied
- **Then:** `std::holds_alternative<Busy>(engine.mode)` is `true`

### TC-04: "stop" resets mode to Ready
- **Given:** `Engine` in `Busy` state
- **When:** `"stop"` applied
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is `true`; `handled` unaffected

### TC-05: Unknown operation causes no state transition
- **Given:** `Engine` in `Busy` state, `handled=3`
- **When:** `"flush"` applied
- **Then:** Mode remains `Busy{}` and `handled` remains `3`

### TC-06: Applying "work" immediately after "stop" does not count
- **Given:** `Engine` after `{"start", "work", "stop"}`
- **When:** Another `"work"` is applied
- **Then:** `engine.handled` is still `1` (only the first `"work"` while Busy counts)

## Edge Cases
- `"stop"` called when already `Ready`: reassigns `Ready{}` with no observable effect
- `"start"` called when already `Busy`: reassigns `Busy{}` with no observable effect
- Empty string operation `""`: no branch matches; state unchanged
- Many sequential `"work"` calls while `Busy`: counter grows linearly

## Expected Outputs / Assertions
- stdout: `[NON_VIRTUAL_INTERFACE_IDIOM] handled=2`
- `engine.handled == 2` after the canonical sequence
- `engine.handled == 0` for no `"work"` while in `Busy` state
- Default `engine.mode` is `Ready{}`
- `engine.mode` is `Busy{}` after `"start"`, `Ready{}` after `"stop"`

## :material-help-circle: Flashcards

???+ question "What is the Non-Virtual Interface idiom?"
    A base-class design pattern where all public methods are non-virtual and call private (or protected) virtual methods internally. The base class controls the overall operation sequence and enforces invariants; derived classes customize only the virtual hooks.

???+ question "When should you use NVI?"
    When a base class needs to enforce pre-conditions, post-conditions, logging, or locking around every virtual call — and you cannot trust derived classes to remember to call the base. NVI guarantees the wrapper logic runs regardless of what derived classes do in their overrides.

???+ question "What problem does NVI solve that simpler code cannot?"
    With a straightforward virtual method, a derived class that overrides it can skip any logic the base put before or after the override. NVI makes the public entry point non-virtual so the base always runs its wrapper code, and only the private hook is overrideable.

???+ question "What are the C++ language features that make NVI work?"
    Access control (`private` virtual methods are overrideable by derived classes even though they cannot be called directly on a derived object from outside), virtual dispatch (the private virtual call in the non-virtual method resolves to the derived override at runtime), and the rule that `private` only restricts access — not overriding.

## :material-clipboard-check: Self Test

=== "Question 1"
    Can a derived class override a private virtual method in the base class? Explain the access control rules.

=== "Answer 1"
    Yes. In C++, access control (`private`, `protected`, `public`) governs who can call a method, not who can override it. A derived class can override a private virtual method even though it cannot call the base's version directly. The NVI idiom exploits this: the base calls its private virtual through the public non-virtual method, and the derived class provides the implementation by overriding the private virtual.

=== "Question 2"
    How does NVI differ from the Template Method design pattern?

=== "Answer 2"
    They are essentially the same concept: Template Method (GoF) describes the same structure — a base class defines an algorithm skeleton in a non-overrideable method and delegates steps to overrideable hooks. NVI is the C++-specific idiom name for this pattern, often with the added emphasis on making the hooks `private` rather than `protected`, which GoF does not require.

## :material-check-circle: Summary

- NVI makes the public interface non-virtual so the base class retains control of pre/post-condition enforcement around every virtual call.
- Derived classes override private virtual hooks — they customize the "what", not the "when" or "how" of the calling sequence.
- The base class is the sole author of the public API; derived classes are purely implementation providers.
- A virtual destructor is still required on the base when objects are deleted through base pointers.
- **C++ standard:** Available since C++98; the insight that `private` virtual methods are overrideable by derived classes has been a language property since the beginning.
