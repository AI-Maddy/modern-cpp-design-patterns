# :material-wrench: Builder

<div class="grid cards" markdown>

- :material-lightbulb-on: **Intuition** — Assemble a complex object step by step, separating what is built from how it is built

- :material-vector-polyline: **Structure** — Director drives a Builder interface; ConcreteBuilder accumulates parts; Product is retrieved at the end

- :material-alert: **Pitfall** — Using Builder for simple objects introduces unnecessary ceremony and indirection

- :material-check-circle: **Use When** — Construction requires many optional parameters or distinct ordered steps (query builders, configuration objects, network packets)

</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    The Builder pattern separates the construction of a complex object from its representation. A Director knows *what steps* to perform; a Builder knows *how* to execute each step for a specific representation. This lets the same construction sequence produce completely different outputs by swapping the builder.

!!! success "Real-World Analogy"
    Ordering a custom sandwich at a deli: the cashier (Director) calls out the steps — bread, protein, toppings, sauce, wrap — and the sandwich artist (ConcreteBuilder) assembles your specific sandwich (Product). A different artist following the same instructions might produce a gluten-free or vegan variant. The customer never touches ingredients directly.

## :material-vector-polyline: Structure

```mermaid
classDiagram
    class Director {
        -builder: Builder
        +construct()
    }
    class Builder {
        <<interface>>
        +buildPartA()
        +buildPartB()
        +getResult() Product
    }
    class ConcreteBuilder {
        +buildPartA()
        +buildPartB()
        +getResult() Product
    }
    class Product {
        +partA: string
        +partB: string
    }

    Director o--> Builder
    Builder <|-- ConcreteBuilder
    ConcreteBuilder ..> Product : creates
```

## :material-book-open-variant: Pattern Analysis

### What This Pattern Does
The Builder pattern is demonstrated here through an `Engine` struct that uses `std::variant<Ready, Busy>` as its `mode` field, enforcing a strict assembly protocol: the engine must be explicitly `start`-ed before work is counted and `stop`-ped when done — mirroring how a builder assembles a product step-by-step only within a valid construction session. The `Engine::apply` method acts as the director, routing each operation string to the correct state-transition or work-counting logic.

### What to Test & How
- State transition to `Busy`: assert `std::holds_alternative<Busy>(engine.mode)` is true immediately after `apply("start")`.
- State transition to `Ready`: assert `std::holds_alternative<Ready>(engine.mode)` after `apply("stop")`.
- Work counting during `Busy` window: call `apply("work")` twice while `Busy` and assert `handled == 2`.
- Work ignored in `Ready` state: call `apply("work")` without prior `start` and assert `handled == 0`.
- Multi-cycle accumulation: apply `start, work, stop, start, work, work, stop` and assert `handled == 3`.
- Unrecognized operations: pass an unknown string and verify state and `handled` are unchanged.
- Output format: capture stdout and assert the exact string `[BUILDER_PATTERN] handled=2`.

### How the Test Cases Were Developed
TC-01 is the canonical program trace from `main` (`start, work, work, stop`) and validates the primary happy path. TC-02 and TC-03 map to the two branch conditions of `apply` — one for `Busy` entry and one for the guard that silences `work` in `Ready` state. TC-04 and TC-05 cover the symmetric reverse transitions (`Busy→Ready` and multi-window accumulation), which require the variant state to correctly track across calls. TC-06 probes the implicit no-op branch for strings that match none of the three recognised operations.

## :material-code-tags: Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Builder Pattern baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace builder_pattern {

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

    }  // namespace builder_pattern

    int main() {
        using namespace builder_pattern;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[BUILDER_PATTERN] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Builder Pattern example: Scenario 1.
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

        std::cout << "Builder Pattern | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Builder Pattern example: Scenario 2.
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

        std::cout << "Builder Pattern | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Builder Pattern example: Scenario 3.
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

        std::cout << "Builder Pattern | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Builder Pattern example: Scenario 4.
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

        std::cout << "Builder Pattern | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Builder Pattern example: Scenario 5.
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

        std::cout << "Builder Pattern | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **Applying Builder to simple objects.** If the object has only 2–3 fields and no ordering constraints, a plain constructor or aggregate initialisation is clearer. Builder adds indirection that pays off only for genuinely complex assembly.
    - **Forgetting to call `getResult()` or equivalent.** The builder accumulates parts internally; if the caller forgets to retrieve the product, the partially built object is silently discarded.
    - **Mutable builder shared between threads.** A single builder instance is inherently stateful. Concurrent step calls without synchronisation produce corrupted products.

!!! danger "Anti-Pattern"
    Chained-setter "Fluent Builder" that returns `*this` but performs no validation between steps. If any step can put the builder into an invalid intermediate state, the caller can retrieve a broken product without realising it. Validate invariants in `build()` / `getResult()`, not silently in each setter.

## :material-flask: Test Plan

## Overview
Demonstrates the Builder pattern via an `Engine` struct that transitions between `Ready` and `Busy` states using `std::variant`, counting work items only while the engine is in the `Busy` state. A fixed sequence of operations (`start`, `work`, `work`, `stop`) drives the engine and the total handled count is printed.

## Unit Under Test
- **File:** `builder-pattern.cpp`
- **Pattern:** Builder
- **Key Types/Functions:** `Engine`, `Engine::apply`, `Mode`, `Ready`, `Busy`

## Test Cases

### TC-01: Full happy-path sequence produces correct handled count
- **Given:** A default-constructed `Engine` (mode = `Ready`, handled = 0)
- **When:** `apply` is called with `"start"`, `"work"`, `"work"`, `"stop"` in that order
- **Then:** `engine.handled` equals `2` and stdout contains `[BUILDER_PATTERN] handled=2`

### TC-02: Work is ignored when engine is in Ready state
- **Given:** A default-constructed `Engine` (mode = `Ready`)
- **When:** `apply("work")` is called without a prior `apply("start")`
- **Then:** `engine.handled` remains `0`

### TC-03: Engine transitions to Busy after "start"
- **Given:** A default-constructed `Engine` in `Ready` mode
- **When:** `apply("start")` is called
- **Then:** `std::holds_alternative<Busy>(engine.mode)` returns `true`

### TC-04: Engine transitions back to Ready after "stop"
- **Given:** An `Engine` in `Busy` mode (after `apply("start")`)
- **When:** `apply("stop")` is called
- **Then:** `std::holds_alternative<Ready>(engine.mode)` returns `true`

### TC-05: Multiple cycles accumulate handled count correctly
- **Given:** A default-constructed `Engine`
- **When:** Sequence `start, work, stop, start, work, work, stop` is applied
- **Then:** `engine.handled` equals `3`

### TC-06: Unrecognized operation string leaves state and count unchanged
- **Given:** An `Engine` in `Ready` state with `handled = 0`
- **When:** `apply("idle")` or any string other than `"start"`, `"stop"`, `"work"` is called
- **Then:** Mode remains `Ready` and `handled` remains `0`

## Edge Cases
- Calling `apply("stop")` on an already-`Ready` engine — no crash, state stays `Ready`
- Calling `apply("start")` on an already-`Busy` engine — mode remains `Busy`, no double-count
- Empty string `apply("")` — neither branch fires, state and count unchanged
- Sequence of only `"work"` calls with no `"start"` — `handled` must stay `0`
- Very long alternating `start`/`stop` sequence without `work` — `handled` must remain `0`

## Expected Outputs / Assertions
- Program exits with return code `0`
- Stdout contains exactly: `[BUILDER_PATTERN] handled=2`
- `engine.handled` is `2` after the four-operation sequence in `main`
- `engine.mode` holds `Ready{}` after the final `"stop"` operation

## :material-help-circle: Flashcards

???+ question "What is the Builder pattern?"
    A creational pattern that separates the construction of a complex object from its representation. A Director orchestrates the build steps via a Builder interface; a ConcreteBuilder executes each step for a specific representation and returns the finished Product.

???+ question "When should you use Builder?"
    Use Builder when an object requires many construction steps, when the same steps must produce different representations, or when construction order matters and should be enforced. It is especially valuable for objects with many optional parameters (avoiding telescoping constructors).

???+ question "What are the key participants in Builder?"
    - **Director** — knows the sequence of build steps but not the concrete types
    - **Builder** — interface declaring each build step
    - **ConcreteBuilder** — implements steps and holds the product under construction
    - **Product** — the complex object being assembled

???+ question "How does Builder differ from Abstract Factory?"
    Abstract Factory creates families of *related objects in one call*; the product is fully formed immediately. Builder assembles *one complex object step by step* over multiple calls; the product is retrieved only after all steps complete. Builder emphasises construction process; Abstract Factory emphasises product families.

## :material-clipboard-check: Self Test

=== "Question 1"
    What problem does the Builder pattern solve?

=== "Answer 1"
    It solves the "telescoping constructor" problem for objects with many optional configuration parameters, and the ordering-constraint problem when an object must be assembled in a specific sequence of steps. It decouples the Director (knows what to build) from the ConcreteBuilder (knows how to build it).

=== "Question 2"
    Name a real-world example of Builder in C++ standard library or embedded systems.

=== "Answer 2"
    `std::ostringstream` acts as a fluent builder: you `<<` parts in sequence and call `str()` to retrieve the assembled string. In embedded systems, a packet builder for a serial protocol assembles header, payload, and checksum fields step by step before handing the complete frame to the transmit buffer.

## :material-check-circle: Summary

- Builder separates *what* is constructed (Director) from *how* each part is assembled (ConcreteBuilder).
- The same Director can produce different Products simply by receiving a different ConcreteBuilder.
- Builder shines when construction has mandatory ordering or many optional steps; it is overkill for simple objects.
- Always validate the final object in `build()` / `getResult()` to prevent partially-constructed products from escaping.
- **C++ tip:** Modern C++ fluent builders return `*this` by reference for method chaining; use `[[nodiscard]]` on `build()` to catch callers who forget to capture the result.
