# :material-cog: Factory Method

<div class="grid cards" markdown>

- :material-lightbulb-on: **Intuition** — Let a subclass decide which concrete class to instantiate, by overriding a single factory method

- :material-vector-polyline: **Structure** — Creator declares the factory method; ConcreteCreator overrides it to return a ConcreteProduct

- :material-alert: **Pitfall** — Proliferating one subclass per product type can create an explosion of small classes

- :material-check-circle: **Use When** — A class cannot know which object it must create, or wants its subclasses to control what gets created

</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    The Factory Method pattern defines an interface for creating an object, but defers the decision of which class to instantiate to subclasses. The Creator class calls its own factory method and uses the returned product, remaining ignorant of the concrete type. Subclasses override the factory method to change the product without changing the Creator's logic.

!!! success "Real-World Analogy"
    A bakery chain (Creator) has a standard process: prepare dough, bake, package. Each franchise (ConcreteCreator) overrides the `makeDough()` step to produce its local specialty — sourdough, brioche, or rye. The headquarters never changes its process; only the franchise decides what dough to make.

## :material-vector-polyline: Structure

```mermaid
classDiagram
    class Creator {
        +factoryMethod() Product
        +operation()
    }
    class ConcreteCreator {
        +factoryMethod() Product
    }
    class Product {
        <<interface>>
        +use()
    }
    class ConcreteProduct {
        +use()
    }

    Creator <|-- ConcreteCreator
    Product <|-- ConcreteProduct
    ConcreteCreator ..> ConcreteProduct : creates
    Creator ..> Product : uses
```

## :material-book-open-variant: Pattern Analysis

### What This Pattern Does
The Factory Method pattern is demonstrated through an `Engine` in the `factory_method_pattern` namespace whose `mode` is a `std::variant<Ready, Busy>`, representing the idea that the factory (the engine) decides at runtime which product-state (`Ready` or `Busy`) to instantiate via `apply`. The method inspects the current variant and the operation string to either switch states or delegate work-counting — analogous to a factory method that selects and constructs the appropriate product subclass based on context.

### What to Test & How
- `Ready→Busy` transition: assert `std::holds_alternative<Busy>(engine.mode)` after `apply("start")`.
- `Busy→Ready` transition: assert `std::holds_alternative<Ready>(engine.mode)` after `apply("stop")`.
- Work counted only in `Busy`: issue `apply("work")` in both states and confirm `handled` increments only while `Busy`.
- Full four-operation sequence: run `start, work, work, stop` and assert `handled == 2` and exact stdout `[FACTORY_METHOD_PATTERN] handled=2`.
- Multiple `Busy` windows: apply `start, work, stop, start, work, work, stop` and assert `handled == 3`.
- No-op for unknown strings: call `apply("reset")` and verify no state change and no count change.

### How the Test Cases Were Developed
TC-01 reproduces the exact sequence executed in `main`, providing a baseline regression check for the full production path. TC-02 and TC-03 were derived by isolating the two `apply` branch conditions — work-before-start (guard path) and the `"start"` operation (variant assignment path) — each representing a distinct code path requiring its own test. TC-04 and TC-05 extend coverage to the symmetric stop transition and to multi-cycle accumulation, which tests that the variant is correctly reassigned on each start/stop rather than being stuck. TC-06 was added to exercise the fall-through (no matching operation) branch.

## :material-code-tags: Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Factory Method Pattern baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace factory_method_pattern {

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

    }  // namespace factory_method_pattern

    int main() {
        using namespace factory_method_pattern;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[FACTORY_METHOD_PATTERN] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Factory Method Pattern example: Scenario 1.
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

        std::cout << "Factory Method Pattern | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Factory Method Pattern example: Scenario 2.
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

        std::cout << "Factory Method Pattern | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Factory Method Pattern example: Scenario 3.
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

        std::cout << "Factory Method Pattern | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Factory Method Pattern example: Scenario 4.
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

        std::cout << "Factory Method Pattern | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Factory Method Pattern example: Scenario 5.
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

        std::cout << "Factory Method Pattern | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **Class explosion.** For every new product variant, a new ConcreteCreator subclass is needed. With many products this becomes unwieldy; consider parameterising the factory method with a type tag or template parameter instead.
    - **Default factory method returning null.** If the base Creator provides a default implementation that returns `nullptr`, callers that forget to subclass will silently receive null products at runtime.
    - **Making the factory method public.** The factory method is an extension point for subclasses, not a public API. Exposing it publicly invites callers to bypass the Creator's logic entirely.

!!! danger "Anti-Pattern"
    Implementing the factory method as a large `if-else` or `switch` on a type tag inside the base Creator. This defeats the pattern's purpose: every new type requires modifying the base class, violating the Open-Closed Principle. If you find yourself doing this, use a registry or template-based factory instead.

## :material-flask: Test Plan

## Overview
Demonstrates the Factory Method pattern via an `Engine` struct in the `factory_method_pattern` namespace that switches between `Ready` and `Busy` states using `std::variant`, counting work items only when the engine is `Busy`. A fixed four-operation sequence (`start`, `work`, `work`, `stop`) exercises state transitions and the result is printed.

## Unit Under Test
- **File:** `factory-method-pattern.cpp`
- **Pattern:** Factory Method
- **Key Types/Functions:** `Engine`, `Engine::apply`, `Mode`, `Ready`, `Busy`

## Test Cases

### TC-01: Happy-path sequence yields handled count of 2
- **Given:** A default-constructed `Engine` (mode = `Ready`, handled = 0)
- **When:** `apply("start")`, `apply("work")`, `apply("work")`, `apply("stop")` are called in sequence
- **Then:** `engine.handled` equals `2` and stdout contains `[FACTORY_METHOD_PATTERN] handled=2`

### TC-02: Work operations before "start" are not counted
- **Given:** A fresh `Engine` in `Ready` state
- **When:** `apply("work")` is called without a preceding `apply("start")`
- **Then:** `engine.handled` remains `0`

### TC-03: "start" operation transitions mode from Ready to Busy
- **Given:** `Engine` with `mode = Ready{}`
- **When:** `apply("start")` is called
- **Then:** `std::holds_alternative<Busy>(engine.mode)` is `true`

### TC-04: "stop" operation transitions mode from Busy to Ready
- **Given:** `Engine` in `Busy` state
- **When:** `apply("stop")` is called
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is `true` and subsequent `work` calls are ignored

### TC-05: Multiple Busy windows accumulate independently
- **Given:** A fresh `Engine`
- **When:** Sequence `start, work, stop, start, work, work, stop` is applied
- **Then:** `engine.handled` equals `3`

### TC-06: Unrecognized operation has no effect on state or count
- **Given:** `Engine` in `Ready` state with `handled = 0`
- **When:** `apply("reset")` is called
- **Then:** Mode remains `Ready{}` and `handled` remains `0`

## Edge Cases
- Repeated `apply("start")` calls on an already-`Busy` engine — mode stays `Busy`, no double-count
- `apply("stop")` on an already-`Ready` engine — no crash, state stays `Ready`
- Empty string `apply("")` — no state change, no count change
- Sequence of only `"work"` — `handled` stays `0` throughout
- Long sequence of alternating `start`/`work` pairs — `handled` increments exactly once per `work` while `Busy`

## Expected Outputs / Assertions
- Program exits with return code `0`
- Stdout contains exactly: `[FACTORY_METHOD_PATTERN] handled=2`
- `engine.handled` equals `2` after the four-operation main sequence
- `engine.mode` holds `Ready{}` after the final `"stop"` call

## :material-help-circle: Flashcards

???+ question "What is the Factory Method pattern?"
    A creational pattern that defines an interface for creating an object in a base class but delegates the decision of which concrete class to instantiate to derived classes. The base class calls the factory method and works with the abstract product; each subclass overrides the method to return a specific product.

???+ question "When should you use Factory Method?"
    Use it when a class cannot know in advance what class of objects it needs to create, when subclasses should control the type of objects the framework creates, or when you want to concentrate object creation knowledge in one overridable point rather than scattering `new ConcreteProduct()` calls.

???+ question "What are the key participants in Factory Method?"
    - **Creator** — declares the `factoryMethod()` and calls it internally; may provide a default implementation
    - **ConcreteCreator** — overrides `factoryMethod()` to return a specific `ConcreteProduct`
    - **Product** — the interface or abstract class for objects the factory method creates
    - **ConcreteProduct** — a specific implementation of the `Product` interface

???+ question "How does Factory Method differ from Abstract Factory?"
    Factory Method relies on *inheritance*: a single subclass overrides one factory method to produce one product type. Abstract Factory relies on *composition*: a factory object implements multiple factory methods to produce a whole family of related products. Abstract Factory often uses Factory Methods internally.

## :material-clipboard-check: Self Test

=== "Question 1"
    What problem does the Factory Method pattern solve?

=== "Answer 1"
    It decouples a class from the concrete types it must instantiate. Instead of hardcoding `new ConcreteProduct()`, the class delegates creation to a `factoryMethod()` that subclasses override. This allows the framework to evolve independently of the specific products it creates.

=== "Question 2"
    Name a real-world example of Factory Method in C++ standard library or embedded systems.

=== "Answer 2"
    `std::allocator<T>::allocate()` is a factory method — the standard library framework calls it; user-defined allocators override it to control exactly how memory is obtained. In embedded systems, a HAL base class might declare `createTimer()` as a factory method; platform-specific subclasses override it to return a hardware-backed or software-simulated timer.

## :material-check-circle: Summary

- Factory Method lets a base class call a creation step without knowing what will be created.
- The key extension point is a single virtual (or policy-based) method; subclasses override it to supply the right product.
- It avoids hardcoding concrete class names in the Creator, keeping the creator and product hierarchies independently extensible.
- Watch out for subclass proliferation: if every product needs a dedicated Creator subclass, reconsider using a parameterised factory or registry.
- **C++ tip:** In modern C++, the factory method often returns `std::unique_ptr<Product>` to express sole ownership. Pair with `override` and `[[nodiscard]]` on the factory method to make misuse a compile-time error.
