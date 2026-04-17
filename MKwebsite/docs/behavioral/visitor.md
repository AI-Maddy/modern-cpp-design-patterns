# :material-walk: Visitor

<div class="grid cards" markdown>

- :material-lightbulb-on: **Intuition** — Add new operations to a fixed object structure without modifying the element classes.
- :material-vector-polyline: **Structure** — Element classes accept a Visitor; ConcreteVisitor implements the operation for each element type.
- :material-alert: **Pitfall** — Adding a new element type requires updating every existing Visitor — the opposite of the Open/Closed Principle for elements.
- :material-check-circle: **Use When** — You need many distinct operations on a stable object structure without polluting element classes.

</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    The Visitor pattern lets you define a new operation on an object structure without changing the classes of the elements it operates on. Each element has an `accept(Visitor&)` method that calls the visitor back with itself, using double dispatch to ensure the correct visitor method runs for each concrete element type.

!!! success "Real-World Analogy"
    Think of a tax auditor (Visitor) visiting different business entities — a corporation, a partnership, a sole proprietorship (Elements). Each entity type has different tax rules. The auditor has specialized calculation logic for each type, but the entities themselves don't implement tax calculations — they just "accept" the auditor and let them do their work. Adding a new auditor type (e.g., a VAT specialist) doesn't require modifying any business entity.

## :material-vector-polyline: Structure

```mermaid
classDiagram
    class Visitor {
        <<interface>>
        +visitConcreteElementA(ConcreteElementA) void
        +visitConcreteElementB(ConcreteElementB) void
    }
    class ConcreteVisitor {
        +visitConcreteElementA(ConcreteElementA) void
        +visitConcreteElementB(ConcreteElementB) void
    }
    class Element {
        <<interface>>
        +accept(Visitor) void
    }
    class ConcreteElementA {
        +accept(Visitor) void
        +operationA() void
    }
    class ConcreteElementB {
        +accept(Visitor) void
        +operationB() void
    }

    Visitor <|-- ConcreteVisitor
    Element <|-- ConcreteElementA
    Element <|-- ConcreteElementB
    ConcreteElementA --> Visitor : calls visitConcreteElementA
    ConcreteElementB --> Visitor : calls visitConcreteElementB
```

## :material-book-open-variant: Pattern Analysis

### What This Pattern Does
The Visitor pattern is demonstrated by an `Engine` struct that accepts string operation visits via `Engine::apply`: each call is a "visit" where the visitor (the string itself) is dispatched to the element (the engine's current state). The `std::variant<Ready, Busy>` mode determines which state-specific behaviour is triggered by the visit — a "start" visit activates the `Busy` element, a "work" visit accepted by the `Busy` element increments `handled`, and a "stop" visit restores the `Ready` element. The visitor does not need to know the engine's internal structure; it only needs to issue the visit string.

### What to Test & How
- Verify the canonical visit sequence `{start, work, work, stop}` produces `handled == 2` and final element `Ready` — in-process field inspection.
- Verify the engine's initial element is `Ready` with `handled == 0` — no visits issued.
- Verify that a "work" visit dispatched to the `Ready` element is rejected — `handled` unchanged.
- Verify each state-switching visit in isolation: "start" activates `Busy`; "stop" activates `Ready`.
- Verify N "work" visits to the `Busy` element accumulate `handled` to N.
- Verify that an unrecognised visit string is ignored by all elements — mode and `handled` unchanged.
- Capture stdout and assert the exact output line from `main()`.

### How the Test Cases Were Developed
TC-01 exercises the full visit sequence from `main()`, covering both state-element visits (start/stop) and work-element visits (2×work). TC-02 establishes the zero-visit baseline confirming the `Ready` element is initially active. TC-03 is derived from the visitor dispatch mechanism: sending "work" to the `Ready` element must produce no change because the `Ready` element does not accept work visits — this directly tests the `holds_alternative<Busy>` dispatch guard. TC-04 and TC-05 verify each element-switching visit atomically. TC-06 sends N=5 work visits to the `Busy` element to confirm the element's accumulation is unbounded. TC-07 issues a visit string that matches no element's accept logic to confirm the engine handles unrecognised visitors gracefully.

## :material-code-tags: Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Visitor Pattern baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace visitor_pattern {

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

    }  // namespace visitor_pattern

    int main() {
        using namespace visitor_pattern;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[VISITOR_PATTERN] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Visitor Pattern example: Scenario 1.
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

        std::cout << "Visitor Pattern | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Visitor Pattern example: Scenario 2.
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

        std::cout << "Visitor Pattern | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Visitor Pattern example: Scenario 3.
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

        std::cout << "Visitor Pattern | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Visitor Pattern example: Scenario 4.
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

        std::cout << "Visitor Pattern | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Visitor Pattern example: Scenario 5.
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

        std::cout << "Visitor Pattern | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **New element type pain**: Adding a new concrete element type requires adding a new `visit()` overload to every existing Visitor interface — a potentially large, error-prone change. Visitor trades easy operation extension for difficult element extension.
    - **Breaking encapsulation**: Visitors often need access to element internals to do their job. If elements expose everything via public accessors to serve visitors, encapsulation is defeated. Prefer friend declarations or a dedicated "introspection interface".
    - **Accumulating visitor state**: Visitors that accumulate results across visits must be careful about their internal state being correct after partial traversals or traversal order changes.

!!! danger "Anti-Pattern"
    Using Visitor when the element hierarchy changes frequently is an anti-pattern. Every new element type breaks all existing visitors. If your element types are unstable, use a different pattern (e.g., Strategy per element, or double dispatch via `std::visit` on `std::variant` which gives compile-time exhaustiveness checking).

## :material-flask: Test Plan

## Overview
Demonstrates the Visitor pattern using an `Engine` struct that accepts string operation commands as "visits", dispatching behaviour based on the current `std::variant<Ready, Busy>` mode and counting the number of "work" visits accepted while in the `Busy` state.

## Unit Under Test
- **File:** `visitor-pattern.cpp`
- **Pattern:** Visitor
- **Key Types/Functions:** `Engine`, `Ready`, `Busy`, `Mode`, `Engine::apply`

## Test Cases

### TC-01: Canonical start-work-work-stop visit sequence produces handled=2
- **Given:** A default-constructed `Engine` (mode=Ready, handled=0)
- **When:** `apply` is called (visited) with `{"start", "work", "work", "stop"}`
- **Then:** `engine.handled == 2` and mode is `Ready`

### TC-02: Engine starts in Ready state with handled=0
- **Given:** A freshly constructed `Engine`
- **When:** No visits are made
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is true and `engine.handled == 0`

### TC-03: A "work" visitor is rejected (not counted) when the engine is in Ready state
- **Given:** An `Engine` in `Ready` state
- **When:** `apply("work")` is called
- **Then:** `engine.handled` stays 0 because the mode guard rejects the visit

### TC-04: A "start" visit transitions the element to Busy state
- **Given:** An `Engine` in `Ready` state
- **When:** `apply("start")` is called
- **Then:** `std::holds_alternative<Busy>(engine.mode)` is true

### TC-05: A "stop" visit transitions the element back to Ready state
- **Given:** An `Engine` in `Busy` state
- **When:** `apply("stop")` is called
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is true

### TC-06: Multiple "work" visits while in Busy state accumulate handled count
- **Given:** An `Engine` after `apply("start")`
- **When:** `apply("work")` is called 4 times
- **Then:** `engine.handled == 4`

### TC-07: An unknown visit type is not dispatched and has no observable effect
- **Given:** An `Engine` in `Busy` state with `handled == 1`
- **When:** `apply("inspect")` is called
- **Then:** Mode remains `Busy` and `handled` remains 1

### TC-08: Printed output matches expected visitor tag and count
- **Given:** The standard `main()` sequence executes
- **When:** The program runs to completion
- **Then:** stdout contains exactly `[VISITOR_PATTERN] handled=2`

## Edge Cases
- Visiting with "start" when already Busy does not count as a "work" visit
- Visiting with "stop" when already Ready is a no-op
- Empty string visitor `""` does not match any visit handler
- Visiting with "work" immediately after "stop" does not increment handled (mode is Ready)

## Expected Outputs / Assertions
- `engine.handled == 2` after the canonical four-visit sequence
- `std::holds_alternative<Ready>(engine.mode)` is true after final "stop" visit
- stdout line: `[VISITOR_PATTERN] handled=2\n`
- `engine.handled == 0` immediately after construction

## :material-help-circle: Flashcards

???+ question "What is the Visitor pattern?"
    A behavioral pattern that lets you define a new operation on an object structure without modifying the element classes. Elements have an `accept(Visitor&)` method; the visitor has a `visit(ConcreteElement&)` overload for each element type. Double dispatch ensures the right visit method runs for each concrete type.

???+ question "When should you use Visitor?"
    Use Visitor when you have a stable object structure (element types rarely change) but need to perform many distinct, unrelated operations on it — AST transformations (type-check, optimize, generate code), document format converters, reporting engines that produce multiple output formats from the same object graph.

???+ question "What are the key participants in Visitor?"
    - **Visitor**: Interface declaring a `visit()` overload for each concrete element type.
    - **ConcreteVisitor**: Implements each `visit()` overload with the operation logic for that element type.
    - **Element**: Interface declaring `accept(Visitor&)`.
    - **ConcreteElement**: Implements `accept()` by calling `visitor.visit(*this)` — this is the double dispatch mechanism.
    - **ObjectStructure**: Holds or enumerates elements; lets visitors traverse them.

???+ question "How does Visitor differ from Iterator?"
    Iterator is about traversal — accessing each element in turn, leaving what you do with it open. Visitor is about operations — applying a specific, type-aware operation to each element in an object structure. Iterator separates traversal from access; Visitor separates the operation from the element. They are often composed: an Iterator provides traversal, and a Visitor provides the operation applied at each step.

## :material-clipboard-check: Self Test

=== "Question 1"
    What problem does the Visitor pattern solve?

=== "Answer 1"
    Visitor solves the problem of performing many distinct, unrelated operations on an object structure without polluting the element classes with those operations. Without Visitor, each new operation (e.g., print, serialize, validate) would require adding a method to every element class — coupling all operations to the element hierarchy. Visitor separates operations from elements: each new operation is a new Visitor class, and existing elements are untouched.

=== "Question 2"
    Name a real-world example of Visitor in C++ standard library or embedded systems.

=== "Answer 2"
    `std::visit` with `std::variant` is the idiomatic C++ Visitor — a variant holds the element (one of several types) and `std::visit` dispatches to the correct overload of a visitor callable, giving compile-time exhaustiveness checking with no virtual dispatch overhead. In compilers (like Clang/LLVM), AST visitors traverse the syntax tree to perform type-checking, optimization, and code generation — all implemented as separate Visitor classes over a stable AST element hierarchy.

## :material-check-circle: Summary

- Visitor adds new operations to a stable object structure without modifying element classes, at the cost of making the element hierarchy harder to extend.
- The double dispatch mechanism (`element.accept(visitor)` → `visitor.visit(*this)`) is the core mechanism — without it, the visitor would need `dynamic_cast` to distinguish element types.
- Use Visitor when operations outnumber element types in rate of change — if elements change as often as operations, another pattern is better.
- Keep visitors stateless where possible; if they must accumulate state, reset it before each traversal.
- **C++ tip:** `std::visit` with `std::variant` is the modern zero-overhead Visitor implementation — the compiler generates a static dispatch table, eliminating virtual function calls entirely. Use an overloaded lambda set (`overloaded{[](TypeA&){...}, [](TypeB&){...}}`) for concise, exhaustively-checked visit logic.
