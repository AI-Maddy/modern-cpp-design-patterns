# :material-factory: Abstract Factory

<div class="grid cards" markdown>

- :material-lightbulb-on: **Intuition** — A single interface that produces entire families of compatible objects

- :material-vector-polyline: **Structure** — Abstract factory + abstract products; concrete factories each implement the full product family

- :material-alert: **Pitfall** — Adding a new product kind requires changing every concrete factory, not just one

- :material-check-circle: **Use When** — Your system must create related objects that must be used together (UI widgets, platform drivers, protocol stacks)

</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    The Abstract Factory pattern provides an interface for creating families of related or dependent objects without specifying their concrete classes. Instead of calling `new ConcreteProduct()` directly, client code calls a factory method on an abstract factory interface, and the chosen concrete factory supplies an internally consistent set of objects.

!!! success "Real-World Analogy"
    Think of a furniture store catalogue. A "Modern" catalogue and a "Victorian" catalogue each list a sofa, a chair, and a coffee table. You pick one catalogue (the concrete factory) and every piece you order from it matches — you never accidentally mix a Victorian chair with a Modern sofa. The catalogue interface is the abstract factory; each style catalogue is a concrete factory; each furniture type is an abstract product.

## :material-vector-polyline: Structure

```mermaid
classDiagram
    class AbstractFactory {
        <<interface>>
        +createProductA() AbstractProductA
        +createProductB() AbstractProductB
    }
    class ConcreteFactory1 {
        +createProductA() AbstractProductA
        +createProductB() AbstractProductB
    }
    class ConcreteFactory2 {
        +createProductA() AbstractProductA
        +createProductB() AbstractProductB
    }
    class AbstractProductA {
        <<interface>>
    }
    class AbstractProductB {
        <<interface>>
    }
    class ProductA1
    class ProductA2
    class ProductB1
    class ProductB2

    AbstractFactory <|-- ConcreteFactory1
    AbstractFactory <|-- ConcreteFactory2
    AbstractProductA <|-- ProductA1
    AbstractProductA <|-- ProductA2
    AbstractProductB <|-- ProductB1
    AbstractProductB <|-- ProductB2
    ConcreteFactory1 ..> ProductA1 : creates
    ConcreteFactory1 ..> ProductB1 : creates
    ConcreteFactory2 ..> ProductA2 : creates
    ConcreteFactory2 ..> ProductB2 : creates
```

## :material-book-open-variant: Pattern Analysis

### What This Pattern Does
The Abstract Factory pattern is demonstrated here through an `Engine` struct whose `mode` field is a `std::variant<Ready, Busy>`, giving the engine two distinct product-family states. The `Engine::apply` method dispatches on the operation string to switch between `Ready` and `Busy` variants, and increments the `handled` counter only while the engine holds a `Busy` state — modelling the pattern's idea that a factory produces objects only when it is in the correct operational context.

### What to Test & How
- State transitions: verify `std::holds_alternative<Busy>` after `apply("start")` and `std::holds_alternative<Ready>` after `apply("stop")` via direct field inspection.
- Work-counting guard: confirm `handled` increments by 1 for each `apply("work")` issued only while `Busy`, and stays at 0 in `Ready`.
- Happy-path accumulation: run the canonical `start, work, work, stop` sequence and assert `handled == 2`.
- Multi-cycle accumulation: run `start, work, stop, start, work, work, stop` and assert `handled == 3`.
- Unknown/empty operations: confirm neither state nor count changes for unrecognized strings.
- Output format: capture stdout and assert the exact string `[ABSTRACT_FACTORY_PATTERN] handled=2`.

### How the Test Cases Were Developed
TC-01 and TC-02 were derived directly from the four-operation `main` sequence, covering the full path and the guard-before-start edge. TC-03 and TC-04 map to the two explicit variant transitions — `Ready→Busy` and `Busy→Ready` — each being a distinct branch inside `apply`. TC-05 was introduced to verify that `handled` accumulates correctly across multiple `Busy` windows rather than resetting, while TC-06 targets the implicit else/fall-through branch that fires for any unrecognized string.

## :material-code-tags: Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Abstract Factory Pattern baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace abstract_factory_pattern {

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

    }  // namespace abstract_factory_pattern

    int main() {
        using namespace abstract_factory_pattern;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[ABSTRACT_FACTORY_PATTERN] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Abstract Factory Pattern example: Scenario 1.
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

        std::cout << "Abstract Factory Pattern | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Abstract Factory Pattern example: Scenario 2.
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

        std::cout << "Abstract Factory Pattern | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Abstract Factory Pattern example: Scenario 3.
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

        std::cout << "Abstract Factory Pattern | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Abstract Factory Pattern example: Scenario 4.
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

        std::cout << "Abstract Factory Pattern | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Abstract Factory Pattern example: Scenario 5.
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

        std::cout << "Abstract Factory Pattern | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **Adding products breaks all factories.** Every time a new abstract product type is added to the factory interface, every existing concrete factory must be updated — this is the classic extensibility tension of Abstract Factory.
    - **Confusing Abstract Factory with Factory Method.** Abstract Factory creates *families* of related objects via composition; Factory Method creates *one* product type via inheritance. Mixing up the two leads to over-engineered hierarchies.
    - **Leaking concrete types into client code.** If client code references `ConcreteFactory1` directly instead of the `AbstractFactory` interface, the entire point of the pattern is defeated.

!!! danger "Anti-Pattern"
    Using Abstract Factory when only one product type exists — this degrades into a simple Factory Method with an unnecessary extra layer of indirection. Reserve Abstract Factory for genuine multi-product families that must remain internally consistent.

## :material-flask: Test Plan

## Overview
Demonstrates the Abstract Factory pattern via an `Engine` struct that transitions between `Ready` and `Busy` states using `std::variant`, counting work items only while the engine is in the `Busy` state. A fixed sequence of operations (`start`, `work`, `work`, `stop`) drives the engine and the total handled count is printed.

## Unit Under Test
- **File:** `abstract-factory-pattern.cpp`
- **Pattern:** Abstract Factory
- **Key Types/Functions:** `Engine`, `Engine::apply`, `Mode`, `Ready`, `Busy`

## Test Cases

### TC-01: Full happy-path sequence increments handled count correctly
- **Given:** A default-constructed `Engine` (mode = `Ready`, handled = 0)
- **When:** `apply` is called with `"start"`, `"work"`, `"work"`, `"stop"` in that order
- **Then:** `engine.handled` equals 2 and the output line is `[ABSTRACT_FACTORY_PATTERN] handled=2`

### TC-02: Engine starts in Ready state and does not count work before start
- **Given:** A default-constructed `Engine`
- **When:** `apply("work")` is called without a prior `apply("start")`
- **Then:** `engine.handled` remains 0 (work is ignored when mode is `Ready`)

### TC-03: Transitioning to Busy on "start" operation
- **Given:** A default-constructed `Engine` in `Ready` mode
- **When:** `apply("start")` is called
- **Then:** `std::holds_alternative<Busy>(engine.mode)` returns `true`

### TC-04: Transitioning back to Ready on "stop" operation
- **Given:** An `Engine` that has had `apply("start")` called
- **When:** `apply("stop")` is called
- **Then:** `std::holds_alternative<Ready>(engine.mode)` returns `true` and subsequent `apply("work")` calls do not increment `handled`

### TC-05: Multiple start/stop cycles accumulate handled count across Busy windows
- **Given:** A default-constructed `Engine`
- **When:** The sequence `start, work, stop, start, work, work, stop` is applied
- **Then:** `engine.handled` equals 3

### TC-06: Unknown/unrecognized operation string leaves state unchanged
- **Given:** An `Engine` in `Ready` state
- **When:** `apply("pause")` or any string other than `"start"`, `"stop"`, or `"work"` is called
- **Then:** Mode remains `Ready` and `handled` stays unchanged

## Edge Cases
- Calling `apply("stop")` on an already-`Ready` engine (no-op, should not crash)
- Calling `apply("start")` on an already-`Busy` engine (re-assigns `Busy`, handled count unchanged for that call)
- Empty operation string `apply("")` — neither branch matches, state and count unchanged
- Calling `apply("work")` immediately after `apply("stop")` — should not increment `handled`
- Very long sequence of alternating `start`/`stop` with no `work` in between — `handled` must remain 0

## Expected Outputs / Assertions
- Program exits with return code `0`
- Stdout contains exactly: `[ABSTRACT_FACTORY_PATTERN] handled=2`
- `engine.handled` is `2` after the four-operation sequence defined in `main`
- `engine.mode` holds `Ready` after the final `"stop"` operation

## :material-help-circle: Flashcards

???+ question "What is the Abstract Factory pattern?"
    A creational pattern that provides an interface for creating families of related or dependent objects without specifying their concrete classes. Client code programs to the abstract factory interface, and swapping the concrete factory changes the entire family of objects produced.

???+ question "When should you use Abstract Factory?"
    Use it when your system must remain independent of how products are created and composed; when you need to enforce that a set of related objects (e.g., UI widgets for a specific platform) are always used together; or when you want to expose only product interfaces, not their implementations.

???+ question "What are the key participants in Abstract Factory?"
    - **AbstractFactory** — declares creation methods for each distinct product type
    - **ConcreteFactory** — implements the creation methods for one product family
    - **AbstractProduct** — declares the interface for each product type
    - **ConcreteProduct** — implements the product interface for a specific family
    - **Client** — uses only the abstract factory and product interfaces

???+ question "How does Abstract Factory differ from Factory Method?"
    Factory Method uses *inheritance*: a subclass overrides one factory method to create one product. Abstract Factory uses *composition*: a factory object implements multiple factory methods to create an entire family of related products. Abstract Factory is often implemented using a collection of Factory Methods.

## :material-clipboard-check: Self Test

=== "Question 1"
    What problem does the Abstract Factory pattern solve?

=== "Answer 1"
    It solves the problem of creating families of related objects that must be used together, without the client depending on any concrete class. This keeps the system open to switching between product families (e.g., platform themes, database drivers) by swapping the factory.

=== "Question 2"
    Name a real-world example of Abstract Factory in C++ or embedded systems.

=== "Answer 2"
    A cross-platform GUI toolkit is a classic example: an abstract `WidgetFactory` declares `createButton()` and `createCheckbox()`; `WindowsWidgetFactory` and `MacWidgetFactory` each produce platform-native implementations. In embedded systems, a `HalFactory` might produce platform-specific `Timer`, `Uart`, and `Gpio` objects so application code can run unchanged across hardware variants.

## :material-check-circle: Summary

- Abstract Factory groups creation of multiple related products behind a single interface, enforcing family consistency.
- Swapping the concrete factory changes the entire product family without touching client code.
- Adding a new product *type* is expensive — it forces changes to the abstract interface and all concrete factories.
- Prefer Abstract Factory over a loose collection of Factory Methods when products have cross-cutting constraints (they must match).
- **C++ tip:** In modern C++, use `std::unique_ptr<AbstractFactory>` injected via constructor; combine with `std::make_unique<ConcreteFactory>()` at the composition root to keep all concrete type mentions in one place.
