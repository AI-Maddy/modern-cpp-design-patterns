# :material-hub: Mediator

<div class="grid cards" markdown>

- :material-lightbulb-on: **Intuition** — Route all inter-object communication through a single hub to eliminate direct dependencies.
- :material-vector-polyline: **Structure** — Colleague objects hold a reference to the Mediator; all interactions go through it.
- :material-alert: **Pitfall** — The Mediator can become a "god object" that knows too much and is impossible to maintain.
- :material-check-circle: **Use When** — Many objects interact in complex, tightly coupled ways that make reuse difficult.

</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    The Mediator pattern defines an object that encapsulates how a set of objects interact. Instead of objects referencing each other directly (creating a tangled web of dependencies), each object only knows about the mediator. This promotes loose coupling and makes it easy to vary the interaction logic independently of the participating objects.

!!! success "Real-World Analogy"
    An air traffic control tower is a classic mediator. Planes (colleagues) don't communicate directly with each other — they all talk to the control tower, which decides landing order, assigns runways, and coordinates traffic. Adding a new plane type doesn't require changing any other plane; it only needs to know how to communicate with the tower.

## :material-vector-polyline: Structure

```mermaid
classDiagram
    class Mediator {
        <<interface>>
        +notify(sender, event) void
    }
    class ConcreteMediator {
        -colleague1: ColleagueA
        -colleague2: ColleagueB
        +notify(sender, event) void
    }
    class ColleagueA {
        -mediator: Mediator
        +operationA() void
    }
    class ColleagueB {
        -mediator: Mediator
        +operationB() void
    }

    Mediator <|-- ConcreteMediator
    ColleagueA --> Mediator : notifies
    ColleagueB --> Mediator : notifies
    ConcreteMediator --> ColleagueA : coordinates
    ConcreteMediator --> ColleagueB : coordinates
```

## :material-book-open-variant: Pattern Analysis

### What This Pattern Does
The Mediator pattern is demonstrated by an `Engine` struct that acts as the central mediator between `Ready` and `Busy` states: when components (the string operation commands) need to interact, they do not communicate directly with each other but instead route all communication through `Engine::apply`. The `Engine` coordinates the state machine — deciding whether to transition mode, increment `handled`, or do nothing — so that the callers remain decoupled from the mode-management logic.

### What to Test & How
- Verify the canonical mediated sequence `{start, work, work, stop}` results in `handled == 2` and mode `Ready` — in-process field inspection.
- Verify the mediator's initial coordination state: no operations routed means `holds_alternative<Ready>` true and `handled == 0`.
- Verify the mediator rejects "work" routing when the engine context is `Ready` — `handled` remains 0.
- Verify each routing command individually: "start" moves context to `Busy`, "stop" returns it to `Ready`.
- Verify repeated "work" routing in `Busy` context accumulates `handled` to any arbitrary N.
- Verify routing an unknown command leaves both mode and `handled` unchanged.
- Capture stdout and assert the expected output line from `main()`.

### How the Test Cases Were Developed
TC-01 exercises the complete round-trip mediated routing from `main()`: start → work × 2 → stop. TC-02 establishes the zero-routing baseline as the reference state before any coordination occurs. TC-03 is derived by supplying the "work" operation to the mediator while it holds `Ready` context — this directly targets the false branch of the `holds_alternative<Busy>` guard. TC-04 and TC-05 decouple the two mode-routing transitions into atomic checks so that a broken transition does not hide behind the other. TC-06 routes five consecutive "work" operations to confirm accumulation is not clamped at two. TC-07 routes a string unknown to the mediator's coordination logic to confirm the engine handles the no-match path without corruption.

## :material-code-tags: Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Mediator Pattern baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace mediator_pattern {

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

    }  // namespace mediator_pattern

    int main() {
        using namespace mediator_pattern;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[MEDIATOR_PATTERN] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Mediator Pattern example: Scenario 1.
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

        std::cout << "Mediator Pattern | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Mediator Pattern example: Scenario 2.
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

        std::cout << "Mediator Pattern | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Mediator Pattern example: Scenario 3.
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

        std::cout << "Mediator Pattern | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Mediator Pattern example: Scenario 4.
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

        std::cout << "Mediator Pattern | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Mediator Pattern example: Scenario 5.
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

        std::cout << "Mediator Pattern | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **God mediator**: Centralising all interactions makes the mediator a single point of complexity. If the mediator grows beyond a few dozen lines of coordination logic, split it into domain-specific sub-mediators.
    - **Bidirectional coupling**: Colleagues that store a raw pointer to the mediator create a lifetime management problem. Use `std::weak_ptr` or an event bus to avoid dangling references.
    - **Synchronous notification chains**: If mediator notifications trigger further mediator notifications synchronously, you risk infinite loops or deeply nested call stacks.

!!! danger "Anti-Pattern"
    Using Mediator to coordinate two objects that have a simple, stable relationship is overkill. A direct reference (or observer callback) is simpler and more transparent. Mediator pays off only when the interaction graph is genuinely complex — three or more colleagues with non-trivial interaction rules.

## :material-flask: Test Plan

## Overview
Demonstrates the Mediator pattern using an `Engine` struct that acts as a central mediator, accepting string operation commands and coordinating state transitions between `Ready` and `Busy` modes while tracking how many "work" commands were processed when the engine was in `Busy` state.

## Unit Under Test
- **File:** `mediator-pattern.cpp`
- **Pattern:** Mediator
- **Key Types/Functions:** `Engine`, `Ready`, `Busy`, `Mode`, `Engine::apply`

## Test Cases

### TC-01: Canonical start-work-work-stop sequence produces handled=2
- **Given:** A default-constructed `Engine` (mode=Ready, handled=0)
- **When:** `apply` is called with `{"start", "work", "work", "stop"}`
- **Then:** `engine.handled == 2` and mode is `Ready`

### TC-02: Engine initialises in Ready state with handled=0
- **Given:** A freshly constructed `Engine`
- **When:** No operations are applied
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is true and `engine.handled == 0`

### TC-03: Mediator does not handle "work" while in Ready state
- **Given:** An `Engine` in `Ready` state
- **When:** `apply("work")` is called
- **Then:** `engine.handled` stays 0

### TC-04: "start" command transitions the mediator to Busy
- **Given:** An `Engine` in `Ready` state
- **When:** `apply("start")` is called
- **Then:** `std::holds_alternative<Busy>(engine.mode)` is true

### TC-05: "stop" command transitions the mediator back to Ready
- **Given:** An `Engine` in `Busy` state
- **When:** `apply("stop")` is called
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is true

### TC-06: Multiple work commands while Busy increment handled accordingly
- **Given:** An `Engine` after `apply("start")`
- **When:** `apply("work")` is called 4 times
- **Then:** `engine.handled == 4`

### TC-07: Unrecognised command has no effect on state or counter
- **Given:** An `Engine` in `Busy` state with `handled == 1`
- **When:** `apply("relay")` is called
- **Then:** Mode remains `Busy` and `handled` remains 1

### TC-08: Printed output matches expected mediator tag and count
- **Given:** The standard `main()` sequence executes
- **When:** The program runs to completion
- **Then:** stdout contains exactly `[MEDIATOR_PATTERN] handled=2`

## Edge Cases
- Double-starting the engine (two consecutive "start" calls) leaves it Busy without changing handled
- Double-stopping the engine (two consecutive "stop" calls) leaves it Ready as a no-op
- An empty string `""` passed to `apply` does not match any branch and is discarded
- Sending all operations in reverse order `{"stop", "work", "work", "start"}` results in handled=0 since "work" is sent while Ready

## Expected Outputs / Assertions
- `engine.handled == 2` after the canonical four-operation sequence
- `std::holds_alternative<Ready>(engine.mode)` is true after final "stop"
- stdout line: `[MEDIATOR_PATTERN] handled=2\n`
- `engine.handled == 0` immediately after construction

## :material-help-circle: Flashcards

???+ question "What is the Mediator pattern?"
    A behavioral pattern that defines an object (the mediator) that centralises communication between a set of objects (colleagues). Colleagues don't reference each other directly; instead, they send all messages through the mediator, reducing the number of direct dependencies from O(n²) to O(n).

???+ question "When should you use Mediator?"
    Use Mediator when many objects interact in complex, tightly coupled ways that make individual objects hard to reuse — UI dialogs with interdependent controls, event bus systems, chat room message routing, or multi-agent coordination systems where each agent's actions affect others.

???+ question "What are the key participants in Mediator?"
    - **Mediator**: Interface defining the `notify(sender, event)` method for colleague communication.
    - **ConcreteMediator**: Implements coordination logic; knows and manages all colleagues.
    - **Colleague**: Base class for participant objects; holds a reference to the mediator and sends all events through it.

???+ question "How does Mediator differ from Observer?"
    Observer establishes a one-to-many notification from a subject to passive observers. Mediator establishes many-to-many communication between active colleagues that all participate equally. In Observer, subjects don't know their observers; in Mediator, the mediator knows and actively coordinates all colleagues. Mediator is more about coordination logic; Observer is about reactive notification.

## :material-clipboard-check: Self Test

=== "Question 1"
    What problem does the Mediator pattern solve?

=== "Answer 1"
    Mediator solves the problem of spaghetti communication between many objects. When N objects all need to interact with each other, you get O(N²) connections that are hard to understand and maintain. By routing all communication through a single mediator, you reduce this to O(N) connections and centralise the coordination logic in one place, making it easier to understand, test, and change interaction rules.

=== "Question 2"
    Name a real-world example of Mediator in C++ standard library or embedded systems.

=== "Answer 2"
    In GUI frameworks, dialog boxes use the Mediator pattern — a dialog class coordinates interactions between buttons, text fields, and checkboxes so they don't need direct references to each other. In embedded systems, a CAN bus message dispatcher acts as a mediator: each ECU (Electronic Control Unit) publishes messages to the bus and the dispatcher routes them to registered handlers, preventing direct ECU-to-ECU coupling.

## :material-check-circle: Summary

- Mediator centralises complex many-to-many object interactions into a single coordinator, reducing coupling from O(N²) to O(N).
- Keep the mediator focused — if it grows too large, it becomes the very "god class" problem it was meant to prevent.
- Use `std::function` callbacks or an event bus (`publish/subscribe`) as a lightweight mediator to avoid the overhead of a full class hierarchy.
- Colleagues should communicate with the mediator via events or method calls — never store direct references to other colleagues.
- **C++ tip:** A simple event bus implemented as `std::unordered_map<EventType, std::vector<std::function<void(Event)>>>` is a zero-dependency mediator that supports dynamic registration and deregistration of colleagues at runtime.
