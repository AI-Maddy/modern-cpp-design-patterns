# :material-content-copy: Prototype

<div class="grid cards" markdown>

- :material-lightbulb-on: **Intuition** — Create new objects by cloning an existing instance rather than constructing from scratch

- :material-vector-polyline: **Structure** — Prototype interface declares `clone()`; ConcretePrototypes implement deep copy; Client clones instead of calling constructors

- :material-alert: **Pitfall** — Shallow copy of a prototype that owns heap resources leads to aliasing bugs and double-free errors

- :material-check-circle: **Use When** — Object creation is expensive, classes are specified at runtime, or you need to snapshot and branch from a known state

</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    The Prototype pattern specifies the kinds of objects to create using a prototypical instance, then creates new objects by copying that prototype. Instead of re-running a costly construction or configuration sequence, the caller clones a pre-configured object and customises the clone — getting all the shared setup for free.

!!! success "Real-World Analogy"
    A cell in biology reproduces by division: it duplicates its own DNA and state rather than building a new cell from raw chemicals. In software, if configuring an object takes significant work (reading config files, establishing connections), cloning a ready instance is the equivalent of cell division — fast and faithful.

## :material-vector-polyline: Structure

```mermaid
classDiagram
    class Prototype {
        <<interface>>
        +clone() Prototype
    }
    class ConcretePrototype1 {
        -field: int
        +clone() Prototype
    }
    class ConcretePrototype2 {
        -field: string
        +clone() Prototype
    }
    class Client {
        -prototype: Prototype
        +operation()
    }

    Prototype <|-- ConcretePrototype1
    Prototype <|-- ConcretePrototype2
    Client o--> Prototype
    Client ..> Prototype : clones
```

## :material-book-open-variant: Pattern Analysis

### What This Pattern Does
The Prototype pattern is illustrated by an `Engine` struct whose `mode` (`std::variant<Ready, Busy>`) and `handled` counter can be copied at any point in the engine's lifecycle — the copy produces an independent prototype that carries forward the original's exact state. The `Engine::apply` method governs state transitions and work counting, so cloning an engine mid-sequence lets callers branch from a known checkpoint without rerunning the full setup sequence.

### What to Test & How
- Basic state transitions: assert variant holds `Busy` after `apply("start")` and `Ready` after `apply("stop")`, using `std::holds_alternative`.
- Work counting guard: call `apply("work")` before `start` and verify `handled` stays at 0.
- Clone independence: copy an engine in `Busy` state, call `apply("work")` on the clone only, and assert the original's `handled` is unchanged.
- Clone fidelity: verify the copy's `mode` and `handled` match the original's at the moment of copying.
- Full happy-path sequence: run `start, work, work, stop` and assert `handled == 2` and stdout equals `[PROTOTYPE_PATTERN] handled=2`.
- Multi-cycle accumulation: apply `start, work, stop, start, work, work, stop` and assert `handled == 3`.

### How the Test Cases Were Developed
TC-01 is taken directly from the `main` sequence and serves as the primary regression check. TC-02 and TC-03 are the prototype-specific cases: they test that a value-copied `Engine` both faithfully mirrors the original's state and remains fully independent after the copy — the two properties that define a correct prototype clone. TC-04 covers the work-guard path, while TC-05 verifies the stop-transition and its side-effect of silencing subsequent work. TC-06 targets the implicit no-op path for unrecognised operation strings.

## :material-code-tags: Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Prototype Pattern baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace prototype_pattern {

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

    }  // namespace prototype_pattern

    int main() {
        using namespace prototype_pattern;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[PROTOTYPE_PATTERN] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Prototype Pattern example: Scenario 1.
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

        std::cout << "Prototype Pattern | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Prototype Pattern example: Scenario 2.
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

        std::cout << "Prototype Pattern | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Prototype Pattern example: Scenario 3.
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

        std::cout << "Prototype Pattern | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Prototype Pattern example: Scenario 4.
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

        std::cout << "Prototype Pattern | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Prototype Pattern example: Scenario 5.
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

        std::cout << "Prototype Pattern | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **Shallow copy with owned resources.** The compiler-generated copy constructor performs a shallow copy. If the prototype owns heap-allocated data (e.g., a raw pointer member), both original and clone will point to the same buffer — leading to double-free or aliasing bugs. Always implement a proper deep-copy constructor when the prototype owns resources.
    - **Forgetting to clone the full object graph.** In a class hierarchy, the default copy constructor copies only the declared members of the static type. If a derived class adds fields, a base-class copy will slice them off silently.
    - **Treating a shared prototype as immutable when it is not.** If the source object is modified after cloning, callers expecting a frozen snapshot are surprised. Document clearly whether the prototype registry holds stable, read-only templates.

!!! danger "Anti-Pattern"
    Using Prototype to avoid writing a proper constructor. If the rationale for cloning is simply that "construction is hard to write", the real fix is to write a clear constructor or factory function. Prototype is justified by *runtime type uncertainty* or *expensive re-initialisation*, not by constructor laziness.

## :material-flask: Test Plan

## Overview
Demonstrates the Prototype pattern via an `Engine` struct in the `prototype_pattern` namespace that manages `Ready`/`Busy` state transitions using `std::variant`, counting work operations only when in `Busy` state. A fixed four-operation sequence drives the engine, and the handled count is printed — modelling an engine that can be cloned (prototyped) at any point in its lifecycle.

## Unit Under Test
- **File:** `prototype-pattern.cpp`
- **Pattern:** Prototype
- **Key Types/Functions:** `Engine`, `Engine::apply`, `Mode`, `Ready`, `Busy`

## Test Cases

### TC-01: Happy-path sequence results in handled count of 2
- **Given:** A default-constructed `Engine` (mode = `Ready`, handled = 0)
- **When:** `apply("start")`, `apply("work")`, `apply("work")`, `apply("stop")` are called
- **Then:** `engine.handled` equals `2` and stdout contains `[PROTOTYPE_PATTERN] handled=2`

### TC-02: Clone of a Busy engine preserves mode and handled count
- **Given:** An `Engine` in `Busy` state with `handled = 1` (after `start` and one `work`)
- **When:** A copy of the engine is made (value copy, since `Engine` is copyable)
- **Then:** The copy has the same `mode` (`Busy`) and same `handled` count (`1`)

### TC-03: Modifying the clone does not affect the original
- **Given:** An original `Engine` and a copy (prototype clone) of it
- **When:** `apply("work")` is called on the clone only
- **Then:** Clone's `handled` increments; original's `handled` remains unchanged

### TC-04: Work is ignored in Ready state
- **Given:** A fresh `Engine` in `Ready` state
- **When:** `apply("work")` is called without prior `apply("start")`
- **Then:** `handled` remains `0`

### TC-05: "stop" transitions Busy engine back to Ready and prevents further counting
- **Given:** `Engine` in `Busy` state
- **When:** `apply("stop")` followed by `apply("work")` is called
- **Then:** Mode is `Ready`; `handled` does not increment from the post-stop `work`

### TC-06: Unrecognized operation string leaves state and count unchanged
- **Given:** `Engine` in `Ready` state
- **When:** `apply("clone")` or any unrecognized string is called
- **Then:** Mode stays `Ready`, `handled` stays `0`

## Edge Cases
- Copy of a `Ready` engine — both original and clone start independent with `handled = 0`
- Repeated `apply("start")` — mode remains `Busy`; no double-counting occurs
- `apply("stop")` on already-`Ready` engine — no crash, no state change
- Empty string operation `apply("")` — no state transition, no count increment
- Long sequence of `work` operations while `Busy` — `handled` increments once per `work`

## Expected Outputs / Assertions
- Program exits with return code `0`
- Stdout contains exactly: `[PROTOTYPE_PATTERN] handled=2`
- `engine.handled` equals `2` after the four-operation sequence in `main`
- `engine.mode` holds `Ready{}` after the final `"stop"` call

## :material-help-circle: Flashcards

???+ question "What is the Prototype pattern?"
    A creational pattern that creates new objects by copying (cloning) an existing instance — the prototype — rather than constructing from scratch. The prototype declares a `clone()` method; concrete prototypes implement it to return a deep copy of themselves.

???+ question "When should you use Prototype?"
    Use it when the cost of initialising a new object is significantly higher than copying an existing one; when the concrete class to instantiate is determined at runtime (e.g., via a registry); or when you need to snapshot an object's state and branch from it without re-running setup logic.

???+ question "What are the key participants in Prototype?"
    - **Prototype** — declares the `clone()` interface
    - **ConcretePrototype** — implements `clone()` with a proper deep copy
    - **Client** — asks the prototype to clone itself instead of calling `new ConcreteType()`
    - **Prototype Registry** (optional) — stores named prototypes for convenient lookup and cloning

???+ question "How does Prototype differ from copy construction in C++?"
    Copy construction is a language-level mechanism; Prototype is a design pattern that adds a polymorphic `clone()` interface on top. `clone()` lets you copy an object through a base-class pointer without knowing the derived type — something the plain copy constructor cannot do because it is not virtual.

## :material-clipboard-check: Self Test

=== "Question 1"
    What problem does the Prototype pattern solve?

=== "Answer 1"
    It solves two problems: (1) expensive object construction — cloning a pre-configured object is faster than rebuilding it; (2) runtime type uncertainty — you can clone an object through a base pointer without knowing its concrete class, because `clone()` is a virtual method that each derived class implements correctly.

=== "Question 2"
    Name a real-world example of Prototype in C++ or embedded systems.

=== "Answer 2"
    A game engine's particle system uses Prototype: a `ParticleTemplate` object is configured once with physics, rendering, and lifetime settings; each emitter clones it to spawn individual particles cheaply. In embedded systems, a configuration object for a peripheral can be prototyped from a validated default configuration, then cloned and tweaked per-instance to avoid re-validating common settings.

## :material-check-circle: Summary

- Prototype creates objects by cloning a pre-built instance, skipping expensive re-initialisation.
- The `clone()` virtual method enables copying through a base-class pointer — an ability plain copy constructors lack.
- Deep copy is mandatory when the prototype owns heap resources; shallow copy causes aliasing and double-free bugs.
- A Prototype Registry maps names to pre-configured prototypes, decoupling callers from any concrete class name.
- **C++ tip:** Implement `clone()` as `virtual std::unique_ptr<Base> clone() const` in the base class; each derived class overrides it with `return std::make_unique<Derived>(*this)`. This gives safe ownership transfer and correct deep copy via the copy constructor.
