# :material-eraser: Type Erasure Idiom

<div class="grid cards" markdown>
- :material-lightbulb-on: **Intuition** — Store objects of any concrete type behind a uniform interface without requiring them to share a common base class
- :material-vector-polyline: **Structure** — An abstract `Concept` interface + a `Model<T>` wrapper that adapts any `T` to it + a handle that owns a `unique_ptr<Concept>`
- :material-alert: **Pitfall** — Type erasure always involves at least one heap allocation and one virtual dispatch; for hot paths this overhead must be weighed deliberately
- :material-check-circle: **Use When** — Building heterogeneous containers (`std::function`, `std::any`) or APIs that must work with any type satisfying a duck-typed interface
</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    Type Erasure decouples a usage interface from concrete types, allowing different types to be stored and called uniformly without inheriting from a common base. Internally it uses a template (`Model<T>`) to bridge any concrete type `T` to an abstract (`Concept`) interface, and stores the model behind a `unique_ptr<Concept>`. To the caller, the type has been "erased" — only the behavior is visible.

!!! success "Real-World Analogy"
    A universal power adapter (type-erased handle) accepts any country's plug (concrete type) and presents a standard socket to your device (Concept interface). You do not need to know whether the original plug is European, American, or British — the adapter abstracts that away. The device only speaks "5V USB", not "French plug".

## :material-vector-polyline: Structure

```mermaid
classDiagram
    class Concept {
        +draw()* pure virtual
        +clone()* unique_ptr~Concept~
    }
    class Model~T~ {
        -T value
        +draw() calls value.draw()
        +clone() returns make_unique~Model~T~~(value)
    }
    class Shape {
        -unique_ptr~Concept~ pConcept
        +draw() pConcept->draw()
    }
    Concept <|-- Model~T~ : implements
    Shape --> Concept : owns via unique_ptr
    note for Model~T~ "Wraps any T that has .draw()\nNo inheritance required on T"
    note for Shape "Caller-facing handle\nType has been erased"
```

## :material-book-open-variant: Pattern Analysis

### What This Pattern Does
The Type Erasure idiom hides concrete type information behind a uniform interface, allowing different types to be stored and used polymorphically without inheritance. In this file, `std::variant<Ready, Busy>` — stored in `Engine::mode` — erases the distinction between the two concrete mode types; `Engine::apply` is the uniform interface that dispatches string commands without exposing the internal `Ready`/`Busy` type details to the caller. Assigning `mode = Busy{}` destroys the old `Ready{}` and stores the new type identity in the variant, demonstrating type-erasure-style type management.

### What to Test & How
- Verify `"start"` sets `std::holds_alternative<Busy>(engine.mode)` to `true` (in-process variant inspection).
- Verify `"stop"` sets `std::holds_alternative<Ready>(engine.mode)` to `true` (in-process variant inspection).
- Verify `"work"` increments `engine.handled` only when `holds_alternative<Busy>` is true (guard-condition unit test).
- Capture stdout and assert the exact string `[TYPE_ERASURE_IDIOM] handled=2` after the canonical four-operation sequence.
- Test the variant type-erasure mechanics: assigning `mode = Busy{}` destroys `Ready{}` and stores `Busy{}`.
- Verify unknown commands do not alter state or counter (negative-path test).

### How the Test Cases Were Developed
TC-01 maps to the canonical execution path. TC-02 tests the `holds_alternative<Busy>` guard before `"start"`. TC-03 and TC-04 independently verify the two state transitions. TC-05 tests the unknown-command fallthrough. TC-06 directly exercises the variant type-erasure mechanism by observing that assigning a new alternative destroys the old one — the core type-erasure property being demonstrated.

## :material-code-tags: Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Type Erasure Idiom baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace type_erasure_idiom {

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

    }  // namespace type_erasure_idiom

    int main() {
        using namespace type_erasure_idiom;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[TYPE_ERASURE_IDIOM] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Type Erasure Idiom example: Scenario 1.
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

        std::cout << "Type Erasure Idiom | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Type Erasure Idiom example: Scenario 2.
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

        std::cout << "Type Erasure Idiom | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Type Erasure Idiom example: Scenario 3.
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

        std::cout << "Type Erasure Idiom | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Type Erasure Idiom example: Scenario 4.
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

        std::cout << "Type Erasure Idiom | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Type Erasure Idiom example: Scenario 5.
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

        std::cout << "Type Erasure Idiom | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **Forgetting `clone()` for copyable type-erased types** — `unique_ptr<Concept>` is non-copyable; to make the handle class copyable, the `Concept` interface must include a `virtual unique_ptr<Concept> clone() const = 0` method that each `Model<T>` implements.
    - **Heap allocation per assignment** — every time the type-erased handle is assigned a new value, a new `Model<T>` is heap-allocated; for high-frequency assignment (e.g., inside a loop), consider small-buffer optimization (SBO) to avoid allocations for small types.
    - **Losing `noexcept` properties** — virtual dispatch through `Concept` cannot be `noexcept`-inferred from `T`'s methods; any `noexcept` guarantees on the concrete type are invisible through the type-erased interface.

!!! danger "Anti-Pattern"
    Using type erasure where a template parameter suffices. If the set of types is known at compile time and you control the call sites, a template parameter is cheaper (no heap allocation, no virtual dispatch, enables full inlining). Type erasure is appropriate only when you need to store or pass types that are not known at compile time, or when you need a heterogeneous container.

## :material-flask: Test Plan

## Overview
Demonstrates the Type Erasure idiom using an `Engine` state machine that hides `Ready`/`Busy` variant details behind the `Engine::apply` public interface, counting dispatched `"work"` operations only during the `Busy` state.

## Unit Under Test
- **File:** `type-erasure-idiom.cpp`
- **Pattern:** Type Erasure Idiom
- **Key Types/Functions:** `Engine`, `Engine::apply`, `Ready`, `Busy`, `Mode`

## Test Cases

### TC-01: Canonical four-op sequence results in handled=2
- **Given:** Default `Engine` (`mode=Ready{}`, `handled=0`)
- **When:** `{"start", "work", "work", "stop"}` applied in order
- **Then:** `engine.handled == 2`; stdout contains `[TYPE_ERASURE_IDIOM] handled=2`

### TC-02: "work" before "start" is not counted
- **Given:** `Engine` in `Ready` state
- **When:** `"work"` applied
- **Then:** `engine.handled` remains `0`; `holds_alternative<Busy>` is false

### TC-03: "start" sets the mode to Busy
- **Given:** Engine in `Ready`
- **When:** `"start"` applied
- **Then:** `std::holds_alternative<Busy>(engine.mode) == true`

### TC-04: "stop" restores Ready mode
- **Given:** Engine in `Busy`
- **When:** `"stop"` applied
- **Then:** `std::holds_alternative<Ready>(engine.mode) == true`

### TC-05: Unrecognised command leaves state and counter unchanged
- **Given:** Engine in `Busy` state with `handled=1`
- **When:** `"erase"` (unknown op) applied
- **Then:** `engine.mode` remains `Busy{}`; `engine.handled` remains `1`

### TC-06: The variant internally erases the concrete type during assignment
- **Given:** `Mode mode{Ready{}}`
- **When:** `mode = Busy{}` assigned
- **Then:** `mode` now holds a `Busy{}`; the old `Ready{}` is destroyed; type identity is managed by the variant

## Edge Cases
- Assigning `mode = Ready{}` when already holding `Ready{}`: no-op at the value level; assignment semantics invoked
- Very long sequence of `"work"` calls in `Busy`: counter grows linearly; no overflow for reasonable input
- Creating `Engine` on the heap (hypothetical `new Engine`): same behaviour; destructor cleans up correctly
- Using `Engine` in a container like `std::vector<Engine>`: copy semantics work without user-defined special members

## Expected Outputs / Assertions
- stdout: `[TYPE_ERASURE_IDIOM] handled=2`
- `engine.handled == 2` after canonical four-op sequence
- `engine.handled == 0` for `{"work"}` alone
- Default `engine.mode` holds `Ready{}`
- After `"start"` mode holds `Busy{}`; after `"stop"` mode holds `Ready{}`

## :material-help-circle: Flashcards

???+ question "What is Type Erasure?"
    A C++ technique for storing and using objects of heterogeneous concrete types through a single uniform interface, without requiring those types to share a common base class. The concrete type is wrapped in a template `Model<T>` that implements an abstract `Concept` interface; the caller holds only a `unique_ptr<Concept>` — the type has been "erased".

???+ question "When should you use Type Erasure?"
    When you need a heterogeneous container of objects with a common behavioral interface but no common base class — for example, a list of "drawable" objects where `Circle`, `Rectangle`, and `Image` are unrelated types. Also when implementing vocabulary types like `std::function`, `std::any`, or custom value-semantic polymorphic wrappers.

???+ question "What problem does Type Erasure solve that simpler code cannot?"
    Inheritance-based polymorphism requires types to derive from a common base, coupling them to the base's design decisions and header. Type Erasure allows any type that satisfies a duck-typed interface to participate without any inheritance, enabling composition from third-party or legacy types that cannot be modified.

???+ question "What are the C++ language features that make Type Erasure work?"
    Class templates (`Model<T>` instantiated for each concrete type), virtual dispatch (the `Concept` interface is abstract, providing runtime polymorphism), `unique_ptr` (for ownership of the model), move semantics (C++11, for efficient value-semantic handles), and optionally small-buffer optimization using `std::aligned_storage` to avoid heap allocation for small types.

## :material-clipboard-check: Self Test

=== "Question 1"
    How do you implement copying for a type-erased handle class that internally uses `unique_ptr<Concept>`?

=== "Answer 1"
    Add a pure virtual `clone()` method to the `Concept` interface: `virtual std::unique_ptr<Concept> clone() const = 0`. Each `Model<T>` implements it by returning `std::make_unique<Model<T>>(value)`. The handle class's copy constructor calls `pConcept->clone()` to get a fresh independent model, enabling deep copy semantics while keeping the concrete type erased.

=== "Question 2"
    What is small-buffer optimization (SBO) in the context of type erasure, and why does it matter?

=== "Answer 2"
    SBO stores small objects (e.g., up to 16 or 32 bytes) in a stack-allocated buffer inside the type-erased handle instead of on the heap. This avoids a heap allocation for small callables or value types, dramatically improving performance for high-frequency use cases like `std::function`. When the concrete type exceeds the buffer size, the implementation falls back to heap allocation. `std::function` in most standard library implementations uses SBO.

## :material-check-circle: Summary

- Type Erasure allows heterogeneous runtime polymorphism without inheritance, using a Concept/Model template pattern internally.
- The three components are: abstract `Concept` (virtual interface), `Model<T>` (template adapter), and a handle owning `unique_ptr<Concept>`.
- Copying requires a virtual `clone()` method on `Concept`; without it, the handle is move-only.
- Performance-sensitive implementations add small-buffer optimization to avoid heap allocation for small types.
- **C++ standard:** The pattern applies from C++11 (requires `unique_ptr` and move semantics); `std::function` (C++11) and `std::any` (C++17) are standard-library examples of type erasure.
