# :material-state-machine: State

<div class="grid cards" markdown>

- :material-lightbulb-on: **Intuition** — An object's behavior changes completely when its internal state changes, as if it became a different object.
- :material-vector-polyline: **Structure** — Context delegates behavior to a State object; swapping the State object changes the Context's behavior.
- :material-alert: **Pitfall** — State classes that reference each other for transitions create tight coupling between states.
- :material-check-circle: **Use When** — An object's behavior depends on its state and must change at runtime based on that state.

</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    The State pattern allows an object to alter its behavior when its internal state changes. It achieves this by delegating state-specific behavior to state objects, rather than using large conditional statements. The context appears to change its class when its state object changes, because the delegated behavior changes completely.

!!! success "Real-World Analogy"
    A vending machine behaves completely differently depending on its state: when idle (no money inserted), pressing a product button does nothing; when money is inserted, pressing a button dispenses a product and returns change; when out of stock, it refuses money. The machine's state governs every action — the same button press produces entirely different behavior in each state.

## :material-vector-polyline: Structure

```mermaid
classDiagram
    class Context {
        -state: State
        +request() void
        +setState(State) void
    }
    class State {
        <<interface>>
        +handle(Context) void
    }
    class ConcreteStateA {
        +handle(Context) void
    }
    class ConcreteStateB {
        +handle(Context) void
    }

    Context --> State : delegates to
    State <|-- ConcreteStateA
    State <|-- ConcreteStateB
    ConcreteStateA ..> Context : may transition
    ConcreteStateB ..> Context : may transition
```

## :material-book-open-variant: Pattern Analysis

### What This Pattern Does
The State pattern is demonstrated most directly here: the `Engine` struct has two concrete state classes, `Ready` and `Busy`, held as alternatives in a `std::variant<Ready, Busy>`. The `Engine::apply` method changes the engine's behaviour based on the current active state — in `Ready`, "start" causes a transition to `Busy` and "work" is ignored; in `Busy`, "work" increments `handled` and "stop" transitions back to `Ready`. The pattern ensures the engine's response to a given string depends entirely on which state object is currently active.

### What to Test & How
- Verify that the state-dependent response to the full sequence `{start, work, work, stop}` is `handled == 2` with final state `Ready` — in-process field inspection.
- Verify the `Ready` state is active at construction and that `handled == 0`.
- Verify that "work" in `Ready` state is ignored (state-specific behaviour: Ready does not process work) — `handled` unchanged.
- Verify the `Ready`→`Busy` transition triggered by "start" in isolation — inspect `holds_alternative<Busy>`.
- Verify the `Busy`→`Ready` transition triggered by "stop" in isolation — inspect `holds_alternative<Ready>`.
- Verify that "work" in `Busy` state accumulates `handled` without limit — test N=5.
- Verify unrecognised strings leave the active state and `handled` unchanged.
- Capture stdout and assert the expected line from `main()`.

### How the Test Cases Were Developed
TC-01 exercises the full state-machine cycle from `main()`, covering every state transition and the state-specific "work" response. TC-02 establishes the initial active-state invariant (Ready, handled=0). TC-03 directly targets the `Ready` state's handling of "work" — the key state-pattern behaviour that distinguishes it from Command or Chain of Responsibility is that the state object itself dictates whether "work" has any effect. TC-04 and TC-05 isolate the two transitions so each can be verified atomically. TC-06 stresses the `Busy` state's "work" response to confirm unbounded accumulation. TC-07 confirms neither state has a side-effect for unrecognised inputs.

## :material-code-tags: Implementation

=== "Main Implementation"
    ```cpp
    /**
     * State Pattern baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace state_pattern {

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

    }  // namespace state_pattern

    int main() {
        using namespace state_pattern;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[STATE_PATTERN] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * State Pattern example: Scenario 1.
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

        std::cout << "State Pattern | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * State Pattern example: Scenario 2.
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

        std::cout << "State Pattern | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * State Pattern example: Scenario 3.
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

        std::cout << "State Pattern | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * State Pattern example: Scenario 4.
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

        std::cout << "State Pattern | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * State Pattern example: Scenario 5.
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

        std::cout << "State Pattern | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **State cross-coupling**: When ConcreteStateA directly instantiates ConcreteStateB to trigger a transition, states become coupled to each other's concrete types. Let the Context manage transitions, or use a state factory.
    - **State explosion**: Adding too many states for minor variations leads to a state-class proliferation problem. Use a single parameterised state with configuration data instead of one class per configuration.
    - **Missing transitions**: Forgetting to handle input events in a given state silently ignores them. For safety-critical systems, every state should have an explicit "illegal transition" handler that asserts or logs the error.

!!! danger "Anti-Pattern"
    Replacing the State pattern with a large `switch(currentState)` statement in every method is the anti-pattern State is designed to eliminate. As states and operations grow, the switch block becomes unmaintainable — each new state requires changes to every method. State localizes all behavior for a state in one place.

## :material-flask: Test Plan

## Overview
Demonstrates the State pattern using an `Engine` struct whose behaviour changes based on its internal `std::variant<Ready, Busy>` state, responding to string operation commands by transitioning states and counting "work" events only when in the `Busy` state.

## Unit Under Test
- **File:** `state-pattern.cpp`
- **Pattern:** State
- **Key Types/Functions:** `Engine`, `Ready`, `Busy`, `Mode`, `Engine::apply`

## Test Cases

### TC-01: Canonical start-work-work-stop sequence produces handled=2
- **Given:** A default-constructed `Engine` (mode=Ready, handled=0)
- **When:** `apply` is called with `{"start", "work", "work", "stop"}`
- **Then:** `engine.handled == 2` and mode is `Ready`

### TC-02: Default state is Ready, handled=0
- **Given:** A freshly constructed `Engine`
- **When:** State fields are read
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is true and `engine.handled == 0`

### TC-03: In Ready state, "work" is not processed (state-dependent behaviour)
- **Given:** An `Engine` in `Ready` state
- **When:** `apply("work")` is called
- **Then:** `engine.handled` stays 0

### TC-04: Applying "start" causes transition to Busy state
- **Given:** An `Engine` in `Ready` state
- **When:** `apply("start")` is called
- **Then:** The state transitions to `Busy`; `std::holds_alternative<Busy>(engine.mode)` is true

### TC-05: Applying "stop" causes transition from Busy back to Ready state
- **Given:** An `Engine` in `Busy` state
- **When:** `apply("stop")` is called
- **Then:** The state transitions to `Ready`; `std::holds_alternative<Ready>(engine.mode)` is true

### TC-06: In Busy state, each "work" increments handled by 1
- **Given:** An `Engine` in `Busy` state
- **When:** `apply("work")` is called N times
- **Then:** `engine.handled == N`

### TC-07: Unrecognised operation does not trigger any state transition
- **Given:** An `Engine` in `Busy` state with `handled == 2`
- **When:** `apply("freeze")` is called
- **Then:** Mode remains `Busy` and `handled` remains 2

### TC-08: Printed output matches expected state-pattern tag and count
- **Given:** The standard `main()` sequence executes
- **When:** The program runs to completion
- **Then:** stdout contains exactly `[STATE_PATTERN] handled=2`

## Edge Cases
- Transitioning from Ready to Busy and back without any "work" ops leaves handled=0
- Calling "start" when already in Busy state does not affect handled (start is not work)
- Calling "stop" when already in Ready state is a no-op (no transition, no count change)
- Empty string `""` passed to apply does not match any branch; state is unchanged

## Expected Outputs / Assertions
- `engine.handled == 2` after the canonical four-operation sequence
- `std::holds_alternative<Ready>(engine.mode)` is true after final "stop"
- stdout line: `[STATE_PATTERN] handled=2\n`
- `engine.handled == 0` immediately after construction

## :material-help-circle: Flashcards

???+ question "What is the State pattern?"
    A behavioral pattern that allows an object to change its behavior when its internal state changes. The object appears to change its class because all behavior is delegated to a State object, and swapping the State object changes the behavior entirely. It replaces large state-based conditionals with polymorphic state classes.

???+ question "When should you use State?"
    Use State when an object's behavior depends on its state and must change at runtime — vending machines, traffic lights, network connections, game character AI, protocol parsers — anywhere you would otherwise write a large `if/else` or `switch` based on an internal status variable.

???+ question "What are the key participants in State?"
    - **Context**: Maintains an instance of a ConcreteState; delegates state-dependent behavior to it; provides an interface for clients.
    - **State**: Interface defining the behavior associated with a state of the Context.
    - **ConcreteState**: Implements behavior for a specific state; may trigger transitions by calling `context.setState()`.

???+ question "How does State differ from Strategy?"
    Both delegate behavior to an interchangeable object, but their intent differs. Strategy encapsulates a family of algorithms that are selected by the client, usually at construction or configuration time. State encapsulates a set of behaviors representing different states, and transitions happen automatically based on the object's lifecycle — the context (not the client) drives state changes.

## :material-clipboard-check: Self Test

=== "Question 1"
    What problem does the State pattern solve?

=== "Answer 1"
    State solves the problem of managing complex, state-dependent behavior without exploding into unmaintainable conditional logic. Without it, each operation method contains a `switch(state)` or `if/else` chain, and adding a new state requires touching every method. State localizes all behavior for a given state into one class — adding a new state means adding one new class, with no changes to existing code.

=== "Question 2"
    Name a real-world example of State in C++ standard library or embedded systems.

=== "Answer 2"
    `std::regex` match states (matching, failed, partial) internally use state transitions. In embedded systems, a communications protocol stack (UART, CAN, USB) implements State: an idle state waits for a start byte, a receiving state accumulates payload bytes, an error state flushes the buffer and waits for resync. `std::variant` with `std::visit` is the idiomatic modern C++ implementation of State for value-semantic state machines.

## :material-check-circle: Summary

- State replaces monolithic state-based conditionals with a hierarchy of state classes, each encapsulating behavior for one state.
- Transitions can be initiated by the State itself (calling `context.setState()`) or by the Context, depending on whether the transition logic belongs to the state or is external policy.
- Keep State classes small and focused — if a state class needs more than a few methods, consider whether it should be split.
- Stateless state objects (no instance data) can be shared via Flyweight/singleton to avoid allocation overhead.
- **C++ tip:** `std::variant<StateA, StateB, StateC>` with `std::visit` implements State with zero heap allocation, type-safe exhaustive dispatch at compile time, and no virtual function overhead — ideal for embedded systems with strict memory constraints.
