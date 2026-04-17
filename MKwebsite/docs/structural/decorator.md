# :material-layers-plus: Decorator

<div class="grid cards" markdown>
- :material-lightbulb-on: **Intuition** — Wrap an object to add new responsibilities at runtime without changing the original class or creating subclasses
- :material-vector-polyline: **Structure** — Decorator implements Component and holds a Component reference; ConcreteDecorators add behavior before/after delegating to it
- :material-alert: **Pitfall** — Deeply nested decorators are hard to debug because the call chain is invisible; ordering of decorators changes observable behavior
- :material-check-circle: **Use When** — You need to add optional, combinable features to objects at runtime without a subclass explosion
</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    The Decorator pattern attaches new responsibilities to an object dynamically by wrapping it in decorator objects that share the same interface. Each decorator adds a layer of behavior by calling the wrapped object and doing something before or after. Because decorators implement the same interface as the object they wrap, they can be stacked arbitrarily.

!!! success "Real-World Analogy"
    A coffee order at a specialty cafe: you start with a plain espresso (the ConcreteComponent). Each addition — milk, caramel syrup, whipped cream — is a Decorator that wraps the previous coffee, adds its own cost and description, and delegates the rest to what it wraps. You can stack any combination without defining a `CaramelMilkWhippedCreamEspresso` subclass.

## :material-vector-polyline: Structure

```mermaid
classDiagram
    class Component {
        <<interface>>
        +operation() string
    }
    class ConcreteComponent {
        +operation() string
    }
    class Decorator {
        #wrappee: Component
        +operation() string
    }
    class ConcreteDecoratorA {
        +operation() string
        -addedBehavior()
    }
    class ConcreteDecoratorB {
        +operation() string
        -addedBehavior()
    }

    Component <|.. ConcreteComponent
    Component <|.. Decorator
    Decorator o-- Component : wraps
    Decorator <|-- ConcreteDecoratorA
    Decorator <|-- ConcreteDecoratorB
```

## :material-book-open-variant: Pattern Analysis

### What This Pattern Does
The Decorator pattern here dynamically adds work-counting behavior to the `Engine` by transitioning it into the `Busy{}` state — the decorator layer. When `apply("start")` is called, the engine is "decorated" with the ability to count work units; `apply("stop")` removes that decoration, returning the engine to its base `Ready{}` behavior. The `std::variant<Ready, Busy>` mode is the mechanism: `Busy{}` wraps the base state and adds the counting responsibility, while `Ready{}` is the undecorated baseline.

### What to Test & How
- Verify that `apply("start")` applies the `Busy` decoration: `std::holds_alternative<Busy>(engine.mode) == true`.
- Verify that `apply("stop")` removes the decoration: `std::holds_alternative<Ready>(engine.mode) == true`.
- Verify that the decorated `Busy` state increments `handled` on each `"work"` call.
- Verify that the undecorated `Ready` state leaves `handled` unchanged on `"work"` — the counting behavior is absent without the decorator.
- Verify that repeated `"start"` does not stack decorators — a second `"start"` while already `Busy` must not multiply the effect of subsequent `"work"` calls.
- Verify that unknown commands pass through both the decorated and undecorated states without side effects.
- Verify multi-cycle decorate/undecorate accumulation correctness.
- Testing approach: in-process `Engine` calls with `std::holds_alternative` assertions; stdout capture to confirm `[DECORATOR_PATTERN] handled=2`.

### How the Test Cases Were Developed
TC-01 maps the canonical four-command sequence that demonstrates a single decorate/undecorate cycle with two work units. TC-02 verifies the core Decorator invariant: behavior is added by entering `Busy{}` and absent in `Ready{}`. TC-03 directly tests the state transitions that apply and remove the decoration. TC-04 checks that decoration is not stackable — a crucial property, since double-decorating would double the counting rate. TC-05 covers the unrecognized-command no-op across both decorated and undecorated states. TC-06 validates multi-cycle accumulation to confirm the decorator correctly accumulates across reapplication.

## :material-code-tags: Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Decorator Pattern baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace decorator_pattern {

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

    }  // namespace decorator_pattern

    int main() {
        using namespace decorator_pattern;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[DECORATOR_PATTERN] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Decorator Pattern example: Scenario 1.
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

        std::cout << "Decorator Pattern | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Decorator Pattern example: Scenario 2.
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

        std::cout << "Decorator Pattern | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Decorator Pattern example: Scenario 3.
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

        std::cout << "Decorator Pattern | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Decorator Pattern example: Scenario 4.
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

        std::cout << "Decorator Pattern | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Decorator Pattern example: Scenario 5.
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

        std::cout << "Decorator Pattern | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **Order dependence:** `LoggingDecorator(CompressionDecorator(stream))` and `CompressionDecorator(LoggingDecorator(stream))` produce different results — the order of stacking matters and is easy to get wrong.
    - **Identity loss:** Because a decorated object is wrapped, `typeid(*obj) == typeid(ConcreteComponent)` is false. Code that relies on type identity or `dynamic_cast` breaks silently.
    - **Too many tiny decorators:** Splitting every feature into its own decorator class produces a large number of micro-classes that are hard to discover and compose — prefer grouping related features.

!!! danger "Anti-Pattern"
    Applying Decorator to replace proper inheritance when the added behavior is always present and never optional. If every instance of the class always needs the same decoration, you are wrapping unnecessarily — just add the behavior to the class directly or use a subclass.

## :material-flask: Test Plan

## Overview
Demonstrates the Decorator Pattern using an `Engine` struct with a `std::variant`-based `Mode` (`Ready`/`Busy`) that models dynamically adding behavior (work-counting) only when a decorating state (`Busy`) is active. The engine processes a sequence of string commands and counts work units only while decorated with the `Busy` state.

## Unit Under Test
- **File:** `decorator-pattern.cpp`
- **Pattern:** Decorator
- **Key Types/Functions:** `Engine`, `Mode`, `Ready`, `Busy`, `Engine::apply`

## Test Cases

### TC-01: Normal operation — start, work twice, stop produces handled=2
- **Given:** A default-constructed `Engine` with `mode=Ready{}` and `handled=0`
- **When:** `apply("start")`, `apply("work")`, `apply("work")`, `apply("stop")` are called in order
- **Then:** `engine.handled` equals `2` and `engine.mode` holds `Ready{}`

### TC-02: Work decoration is absent in Ready state — handled stays 0
- **Given:** `Engine` in `Ready{}` (no start issued)
- **When:** `apply("work")` is called one or more times
- **Then:** `engine.handled` remains `0`

### TC-03: Decoration (Busy state) is applied on "start" and removed on "stop"
- **Given:** A default-constructed `Engine`
- **When:** `apply("start")` is called
- **Then:** `std::holds_alternative<Busy>(engine.mode)` is `true`; after `apply("stop")` it is `false`

### TC-04: Repeated "start" does not stack decoration
- **Given:** `Engine` in `Busy{}` after `apply("start")`
- **When:** `apply("start")` is called again, then `apply("work")`
- **Then:** `engine.handled` equals `1`; there is no double-decoration effect

### TC-05: Unknown operation string is a no-op at both decoration levels
- **Given:** `Engine` in any state
- **When:** `apply("wrap")` or `apply("")` is called
- **Then:** Neither `mode` nor `handled` changes

### TC-06: Multiple decorate/undecorate cycles accumulate correctly
- **Given:** A default-constructed `Engine`
- **When:** Sequence `"start","work","stop","start","work","work","stop"` is applied
- **Then:** `engine.handled` equals `3`

## Edge Cases
- `apply("")` (empty string) must not crash; the `==` comparisons simply do not match any branch.
- `apply("Work")` (wrong case) must be treated as unknown and ignored.
- Issuing `apply("stop")` when `mode` is already `Ready{}` must not alter state.
- The `handled` counter starts at `0` and is monotonically non-decreasing during a run.

## Expected Outputs / Assertions
- Stdout line: `[DECORATOR_PATTERN] handled=2`
- `engine.handled == 2` after canonical sequence `{"start","work","work","stop"}`
- `std::holds_alternative<Busy>(engine.mode) == true` after `"start"`
- `std::holds_alternative<Ready>(engine.mode) == true` after `"stop"`
- `engine.handled == 0` when `"work"` is applied without first calling `"start"`

## :material-help-circle: Flashcards

???+ question "What is the Decorator pattern?"
    Decorator attaches additional responsibilities to an object dynamically by wrapping it in decorator objects that implement the same interface. It provides a flexible, composable alternative to subclassing for extending behavior, because decorators can be stacked in any order and combination at runtime.

???+ question "When should you use Decorator?"
    Use Decorator when you need to add optional, independently combinable features to objects at runtime — for example, adding encryption, compression, and logging to a data stream in any combination. It is especially valuable when subclassing would produce an exponential number of classes (one per combination of features).

???+ question "What are the key participants in Decorator?"
    - **Component:** The interface that both the concrete component and all decorators implement.
    - **ConcreteComponent:** The base object being decorated.
    - **Decorator:** An abstract class that implements Component and holds a reference to a Component (the wrappee).
    - **ConcreteDecorator:** Adds specific behavior before or after delegating to the wrappee.

???+ question "How does Decorator differ from Composite?"
    Both recursively compose objects with the same interface, but Decorator is linear (each wraps exactly one component) and adds behavior. Composite is tree-shaped (each node may have multiple children) and aggregates behavior. Decorator is about augmentation; Composite is about structure.

## :material-clipboard-check: Self Test

=== "Question 1"
    What problem does the Decorator pattern solve?

=== "Answer 1"
    Decorator solves the combinatorial subclass explosion that occurs when you need to add features independently. Instead of creating a subclass for every combination (e.g., `EncryptedCompressedLoggedStream`), you create one decorator per feature and compose them at runtime: `Logging(Compressed(Encrypted(stream)))`.

=== "Question 2"
    Name a real-world example of Decorator in the C++ standard library or embedded systems.

=== "Answer 2"
    C++ I/O streams use the Decorator pattern: `std::ifstream` (base) can be wrapped with `std::istream` adapters that add buffering, filtering, or formatting. In embedded systems, a sensor driver that layers a `MovingAverageFilter` decorator over a raw `ADC` sensor (both implementing `ISensor::read()`) follows the Decorator pattern, allowing the filter to be applied or removed without changing the sensor class.

## :material-check-circle: Summary

- Decorator adds behavior to objects at runtime without modifying the class or creating a subclass hierarchy.
- Decorators and their wrappees share the same interface, making them interchangeable from the client's perspective.
- Stacking is powerful but order-sensitive — document the expected decorator application order clearly.
- Each decorator should add exactly one responsibility; combining multiple responsibilities in one decorator violates the Single Responsibility Principle.
- **C++ tip:** In modern C++, CRTP (Curiously Recurring Template Pattern) and mixin classes can implement Decorator behavior at compile time with zero virtual dispatch overhead, which is essential in performance-critical embedded or game engine code.
