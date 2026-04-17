# :material-swap-horizontal: Strategy

<div class="grid cards" markdown>

- :material-lightbulb-on: **Intuition** — Define interchangeable algorithms and let the client select one at runtime without changing client code.
- :material-vector-polyline: **Structure** — Context delegates to a Strategy interface; ConcreteStrategy classes provide the implementations.
- :material-alert: **Pitfall** — Clients must understand the differences between strategies to choose correctly — bad defaults cause subtle bugs.
- :material-check-circle: **Use When** — You have multiple variants of an algorithm and want to select or swap them independently from client code.

</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    The Strategy pattern defines a family of algorithms, encapsulates each one, and makes them interchangeable. It lets the algorithm vary independently from clients that use it. The client (Context) delegates the algorithm to a Strategy object, which can be swapped at construction time or runtime without changing the client's code.

!!! success "Real-World Analogy"
    Think of GPS navigation apps: you choose a route strategy — fastest, shortest, avoid tolls, avoid highways. The navigation app (Context) uses whichever route algorithm (Strategy) you select. Swapping from "fastest" to "avoid tolls" changes the route completely without changing how the app displays it or handles user input.

## :material-vector-polyline: Structure

```mermaid
classDiagram
    class Context {
        -strategy: Strategy
        +setStrategy(Strategy) void
        +executeStrategy() void
    }
    class Strategy {
        <<interface>>
        +execute(data) Result
    }
    class ConcreteStrategyA {
        +execute(data) Result
    }
    class ConcreteStrategyB {
        +execute(data) Result
    }

    Context --> Strategy : delegates to
    Strategy <|-- ConcreteStrategyA
    Strategy <|-- ConcreteStrategyB
```

## :material-book-open-variant: Pattern Analysis

### What This Pattern Does
The Strategy pattern is demonstrated by an `Engine` struct that selects a processing strategy at runtime based on its `std::variant<Ready, Busy>` mode: in `Ready` mode the engine uses a "do-nothing" strategy for "work" operations, while in `Busy` mode it uses an "increment" strategy. The "start" and "stop" operations switch the active strategy by changing the variant's active type. The `apply` method is the context that delegates to whichever strategy is currently selected, keeping the two strategies (`Ready`-mode logic and `Busy`-mode logic) interchangeable and decoupled from the caller.

### What to Test & How
- Verify the canonical strategy sequence `{start, work, work, stop}` selects the "increment" strategy twice, giving `handled == 2` and final mode `Ready` — in-process field inspection.
- Verify the initial active strategy is the "do-nothing" strategy (Ready, handled=0).
- Verify the "do-nothing" strategy correctly ignores "work" — `handled` stays 0 when strategy is Ready.
- Verify the strategy switch triggered by "start" (to "increment" strategy) in isolation.
- Verify the strategy switch triggered by "stop" (back to "do-nothing" strategy) in isolation.
- Verify the "increment" strategy accumulates correctly to N with N "work" calls.
- Verify that supplying an unrecognised string leaves the active strategy and `handled` unchanged.
- Capture stdout and assert the exact expected line.

### How the Test Cases Were Developed
TC-01 exercises the complete strategy-switch cycle from `main()`: switch to increment strategy, apply it twice, switch back to do-nothing. TC-02 verifies the initial strategy selection before any switching occurs. TC-03 tests the do-nothing strategy's rejection of "work" — the essential distinction that confirms two different strategies are active at different times. TC-04 and TC-05 isolate each strategy-switch operation atomically to prevent one broken switch from hiding inside the full sequence. TC-06 runs the increment strategy N=5 times to confirm unbounded accumulation. TC-07 confirms that neither strategy responds to unrecognised inputs.

## :material-code-tags: Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Strategy Pattern baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace strategy_pattern {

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

    }  // namespace strategy_pattern

    int main() {
        using namespace strategy_pattern;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[STRATEGY_PATTERN] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Strategy Pattern example: Scenario 1.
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

        std::cout << "Strategy Pattern | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Strategy Pattern example: Scenario 2.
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

        std::cout << "Strategy Pattern | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Strategy Pattern example: Scenario 3.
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

        std::cout << "Strategy Pattern | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Strategy Pattern example: Scenario 4.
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

        std::cout << "Strategy Pattern | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Strategy Pattern example: Scenario 5.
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

        std::cout << "Strategy Pattern | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **Strategy selection logic leaking into clients**: If clients contain large `if/else` blocks to choose a strategy, you've moved the complexity without removing it. Use a factory or a registry to map configuration values to strategy objects.
    - **Strategies sharing mutable state**: Strategies that write to shared global or static state are not truly interchangeable — swapping strategies can produce different results depending on prior strategy execution. Keep strategies stateless or ensure state is properly reset.
    - **Over-abstracting single-algorithm contexts**: If a context will always use exactly one algorithm and never swap it, Strategy adds indirection with no benefit. A direct implementation is simpler.

!!! danger "Anti-Pattern"
    Creating a Strategy hierarchy for behavior that differs only by a constant (e.g., a multiplier) is over-engineering. Pass the constant as a constructor parameter to a single strategy class instead of creating one subclass per constant value.

## :material-flask: Test Plan

## Overview
Demonstrates the Strategy pattern using an `Engine` struct that selects its processing strategy based on its `std::variant<Ready, Busy>` mode, executing the "work" strategy only while in the `Busy` mode and using "start"/"stop" commands to switch between available strategies.

## Unit Under Test
- **File:** `strategy-pattern.cpp`
- **Pattern:** Strategy
- **Key Types/Functions:** `Engine`, `Ready`, `Busy`, `Mode`, `Engine::apply`

## Test Cases

### TC-01: Canonical start-work-work-stop sequence produces handled=2
- **Given:** A default-constructed `Engine` (mode=Ready, handled=0)
- **When:** `apply` is called with `{"start", "work", "work", "stop"}`
- **Then:** `engine.handled == 2` and mode is `Ready`

### TC-02: Default strategy is Ready, handled=0
- **Given:** A freshly constructed `Engine`
- **When:** State fields are read
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is true and `engine.handled == 0`

### TC-03: Ready strategy ignores "work" commands
- **Given:** An `Engine` in `Ready` state (Ready strategy active)
- **When:** `apply("work")` is called
- **Then:** `engine.handled` stays 0 because the Ready strategy does not process work

### TC-04: "start" switches the active strategy from Ready to Busy
- **Given:** An `Engine` in `Ready` state
- **When:** `apply("start")` is called
- **Then:** `std::holds_alternative<Busy>(engine.mode)` is true

### TC-05: "stop" switches the active strategy from Busy back to Ready
- **Given:** An `Engine` in `Busy` state
- **When:** `apply("stop")` is called
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is true

### TC-06: Busy strategy processes each "work" command once
- **Given:** An `Engine` in `Busy` state
- **When:** `apply("work")` is called 3 times
- **Then:** `engine.handled == 3`

### TC-07: Unknown command does not change the active strategy
- **Given:** An `Engine` in `Busy` state with `handled == 1`
- **When:** `apply("skip")` is called
- **Then:** Mode remains `Busy` and `handled` remains 1

### TC-08: Printed output matches expected strategy tag and count
- **Given:** The standard `main()` sequence executes
- **When:** The program runs to completion
- **Then:** stdout contains exactly `[STRATEGY_PATTERN] handled=2`

## Edge Cases
- Switching from Busy back to Ready and then issuing "work" gives no additional increment
- Switching to Busy twice in a row does not double-count work
- An empty operation string does not match any strategy selection or execution branch
- Strategy switch via "start"/"stop" does not reset the `handled` counter

## Expected Outputs / Assertions
- `engine.handled == 2` after the canonical four-operation sequence
- `std::holds_alternative<Ready>(engine.mode)` is true after final "stop"
- stdout line: `[STRATEGY_PATTERN] handled=2\n`
- `engine.handled == 0` immediately after construction

## :material-help-circle: Flashcards

???+ question "What is the Strategy pattern?"
    A behavioral pattern that defines a family of algorithms, encapsulates each one in a separate class, and makes them interchangeable. The client (Context) delegates its algorithm to a Strategy object, which can be changed without modifying the context, enabling algorithm selection at runtime.

???+ question "When should you use Strategy?"
    Use Strategy when you have multiple variants of an algorithm (sorting, compression, validation, routing) and want to select or swap them independently from the code that uses them — configuration-driven behavior, A/B testing different algorithms, or providing platform-specific implementations behind a common interface.

???+ question "What are the key participants in Strategy?"
    - **Strategy**: Interface declaring the algorithm method (e.g., `execute(data)`).
    - **ConcreteStrategy**: Implements the algorithm; each subclass provides a different variant.
    - **Context**: Configured with a ConcreteStrategy; delegates execution to it; provides data needed by the strategy.

???+ question "How does Strategy differ from Template Method?"
    Both extract variable behavior from a fixed structure, but they differ in mechanism. Template Method uses inheritance — a base class defines the skeleton and subclasses override specific steps. Strategy uses composition — the algorithm is entirely encapsulated in a separate class injected into the context. Strategy is more flexible (swap at runtime); Template Method is simpler (no extra objects, works at compile time).

## :material-clipboard-check: Self Test

=== "Question 1"
    What problem does the Strategy pattern solve?

=== "Answer 1"
    Strategy solves the problem of algorithm proliferation — when a class needs to support multiple ways of doing the same thing, adding all variants directly to the class leads to a bloated class with complex conditionals. Strategy extracts each variant into its own class, making it easy to add new algorithms without modifying existing code and allowing the algorithm to be selected or changed at runtime.

=== "Question 2"
    Name a real-world example of Strategy in C++ standard library or embedded systems.

=== "Answer 2"
    `std::sort` accepts a custom comparator — this comparator is a Strategy for the ordering algorithm. `std::unique_ptr`'s deleter template parameter is a compile-time Strategy for resource release. In embedded systems, a CRC computation module can accept a polynomial as a strategy object, switching between CRC-8, CRC-16, and CRC-32 without changing the framing logic.

## :material-check-circle: Summary

- Strategy encapsulates interchangeable algorithms behind a common interface, decoupling algorithm selection from algorithm use.
- Prefer composition over inheritance — inject the strategy via constructor or setter rather than subclassing the context.
- Keep strategies stateless where possible so they can be shared (Flyweight) without thread-safety concerns.
- A `std::function<Result(Data)>` is the simplest C++ Strategy — no class hierarchy needed for single-method strategies.
- **C++ tip:** Template-based policy injection (passing the strategy as a template parameter) provides zero-overhead Strategy selection at compile time. `std::sort<std::vector<int>::iterator, std::greater<int>>` is a compile-time Strategy. Use virtual dispatch only when runtime switching is genuinely needed.
