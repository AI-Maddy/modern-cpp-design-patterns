# :material-content-save: Memento

<div class="grid cards" markdown>

- :material-lightbulb-on: **Intuition** — Snapshot an object's state so it can be restored later without exposing its internals.
- :material-vector-polyline: **Structure** — Originator creates Mementos; Caretaker stores them; only Originator can read Memento state.
- :material-alert: **Pitfall** — Storing large or frequent snapshots consumes significant memory; use incremental deltas instead.
- :material-check-circle: **Use When** — You need undo/rollback/checkpoint without violating the object's encapsulation.

</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    The Memento pattern captures and externalizes an object's internal state so that the object can be restored to this state later, without violating encapsulation. The originator creates a memento containing a snapshot of its current state, and only the originator can read a memento's contents — external caretakers can only store and pass them around opaquely.

!!! success "Real-World Analogy"
    Think of a video game save file. The game engine (Originator) writes all the player's current state — health, inventory, position — into a save file (Memento). The file system (Caretaker) stores the file without understanding its contents. When the player loads the game, the engine reads back from the save file and restores exactly where they left off.

## :material-vector-polyline: Structure

```mermaid
classDiagram
    class Originator {
        -state: State
        +createMemento() Memento
        +restore(Memento) void
        +setState(State) void
    }
    class Memento {
        -savedState: State
        +getState() State
    }
    class Caretaker {
        -history: list~Memento~
        +save(Memento) void
        +undo() Memento
    }

    Originator --> Memento : creates
    Caretaker --> Memento : stores
    Originator ..> Caretaker : requests restore
```

## :material-book-open-variant: Pattern Analysis

### What This Pattern Does
The Memento pattern is demonstrated by an `Engine` struct whose `std::variant<Ready, Busy>` mode acts as the internal state that can be captured (as a `Ready` or `Busy` value) and restored. Each call to `Engine::apply` modifies the current state: "start" saves the transition to `Busy`, "stop" restores the `Ready` state, and "work" (while `Busy`) increments `handled` as the observable side-effect of operating in the saved state. The pattern's essence — capturing and restoring object state without exposing its representation — is embodied in how the variant holds and replaces the active state type.

### What to Test & How
- Verify the canonical sequence `{start, work, work, stop}` correctly captures the `Busy` state, accumulates `handled == 2`, and then restores `Ready` — in-process field inspection.
- Verify the initial saved state: `Engine` constructed with no operations has `holds_alternative<Ready>` true and `handled == 0`.
- Verify that attempting to operate ("work") while in the `Ready` saved state does not alter `handled`.
- Verify each state-capture and state-restore operation in isolation: "start" saves `Busy`; "stop" restores `Ready`.
- Verify that repeated "work" operations while in the `Busy` saved state accumulate `handled` correctly to N.
- Verify that an unrecognised string leaves the saved state and `handled` unchanged.
- Capture stdout and assert the expected line from `main()`.

### How the Test Cases Were Developed
TC-01 exercises the full capture-operate-restore cycle present in `main()`: the state is captured as `Busy`, two work operations are applied, and `Ready` is restored. TC-02 validates the state at construction — the zero-operation baseline before any memento transitions occur. TC-03 directly targets the `holds_alternative<Busy>` guard: supplying "work" while in the `Ready` saved state must leave `handled` unchanged, confirming the guard correctly rejects operations in the wrong saved context. TC-04 and TC-05 test each memento transition atomically so a broken save (Ready→Busy) or restore (Busy→Ready) is isolated. TC-06 probes accumulation depth beyond the canonical 2 to verify the `handled` increment is not bounded. TC-07 passes an unknown string to confirm no memento transition is triggered inadvertently.

## :material-code-tags: Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Memento Pattern baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace memento_pattern {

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

    }  // namespace memento_pattern

    int main() {
        using namespace memento_pattern;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[MEMENTO_PATTERN] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Memento Pattern example: Scenario 1.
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

        std::cout << "Memento Pattern | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Memento Pattern example: Scenario 2.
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

        std::cout << "Memento Pattern | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Memento Pattern example: Scenario 3.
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

        std::cout << "Memento Pattern | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Memento Pattern example: Scenario 4.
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

        std::cout << "Memento Pattern | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Memento Pattern example: Scenario 5.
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

        std::cout << "Memento Pattern | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **Memory explosion**: Creating a memento on every change without a bounded history stack exhausts memory, especially for objects with large state (e.g., a canvas with millions of pixels). Limit history depth or use copy-on-write delta snapshots.
    - **Shallow copy**: If the Originator's state contains pointers or references, a shallow copy in the memento will share the pointed-to data, making "restore" incorrect. Always deep copy or use value semantics (e.g., `std::vector`, `std::string`).
    - **Breaking encapsulation via accessors**: Adding `getState()` to the Memento with public access defeats encapsulation. Use friend declarations or nested classes so only the Originator can read memento contents.

!!! danger "Anti-Pattern"
    Storing the Originator's entire object graph in a memento when only a few fields actually change. This creates huge, slow snapshots. Instead, identify the minimal state needed for restoration and snapshot only those fields, or store the delta (the inverse operation) rather than the full state.

## :material-flask: Test Plan

## Overview
Demonstrates the Memento pattern using an `Engine` struct that captures and restores state via a `std::variant<Ready, Busy>` mode, applying string operation commands and incrementing a `handled` counter only for "work" commands received while the engine is in the `Busy` state.

## Unit Under Test
- **File:** `memento-pattern.cpp`
- **Pattern:** Memento
- **Key Types/Functions:** `Engine`, `Ready`, `Busy`, `Mode`, `Engine::apply`

## Test Cases

### TC-01: Canonical start-work-work-stop sequence produces handled=2
- **Given:** A default-constructed `Engine` (mode=Ready, handled=0)
- **When:** `apply` is called with `{"start", "work", "work", "stop"}`
- **Then:** `engine.handled == 2` and mode is `Ready`

### TC-02: Engine starts in Ready state with handled=0
- **Given:** A freshly constructed `Engine`
- **When:** No operations are applied
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is true and `engine.handled == 0`

### TC-03: Snapshot of initial state: mode=Ready, handled=0
- **Given:** A new `Engine` before any `apply` calls
- **When:** The state fields are read
- **Then:** `mode` holds `Ready{}` and `handled` is 0 — this represents the initial memento

### TC-04: After "start", a state snapshot would capture mode=Busy
- **Given:** An `Engine` after `apply("start")`
- **When:** The mode field is read
- **Then:** `std::holds_alternative<Busy>(engine.mode)` is true

### TC-05: After "stop", state reverts to Ready (simulating a restore)
- **Given:** An `Engine` in `Busy` state after `apply("start")`
- **When:** `apply("stop")` is called
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is true, simulating state restoration

### TC-06: "work" before "start" does not change handled (invalid state for mementos)
- **Given:** An `Engine` in `Ready` state
- **When:** `apply("work")` is called
- **Then:** `engine.handled` stays 0

### TC-07: Multiple "work" commands in Busy state accumulate handled count
- **Given:** An `Engine` after `apply("start")`
- **When:** `apply("work")` is called 5 times
- **Then:** `engine.handled == 5`

### TC-08: Printed output matches expected memento tag and count
- **Given:** The standard `main()` sequence executes
- **When:** The program runs to completion
- **Then:** stdout contains exactly `[MEMENTO_PATTERN] handled=2`

## Edge Cases
- Restoring state (applying "stop") after no "work" ops gives handled=0
- Double "start" does not increment handled because "start" is not a "work" op
- Unknown ops are silently discarded and do not alter the memento-relevant fields
- The Mode variant cleanly alternates between Ready and Busy; no third state exists

## Expected Outputs / Assertions
- `engine.handled == 2` after the canonical four-operation sequence
- `std::holds_alternative<Ready>(engine.mode)` is true after final "stop"
- stdout line: `[MEMENTO_PATTERN] handled=2\n`
- `engine.handled == 0` immediately after construction

## :material-help-circle: Flashcards

???+ question "What is the Memento pattern?"
    A behavioral pattern that captures and externalizes an object's internal state (without violating encapsulation) so the object can be restored to that state later. The Originator creates a Memento, the Caretaker stores it opaquely, and only the Originator can interpret the Memento's contents.

???+ question "When should you use Memento?"
    Use Memento when you need undo/redo, rollback transactions, checkpoint-and-restart, or time-travel debugging — any scenario where you must save and restore an object's state without allowing external code to inspect or modify that saved state directly.

???+ question "What are the key participants in Memento?"
    - **Originator**: The object whose state is to be saved; creates Mementos and restores from them.
    - **Memento**: Stores the Originator's internal state; only the Originator can access the state inside it.
    - **Caretaker**: Requests saves and passes Mementos back for restore; never looks inside a Memento.

???+ question "How does Memento differ from Prototype?"
    Prototype clones an object to create a new independent copy — the focus is on creating objects. Memento snapshots an object's state for later restoration — the focus is on reversibility. Prototype produces a new working object; Memento produces an opaque token that only the originator can use.

## :material-clipboard-check: Self Test

=== "Question 1"
    What problem does the Memento pattern solve?

=== "Answer 1"
    Memento solves the problem of saving and restoring an object's state without breaking its encapsulation. Without Memento, implementing undo requires either exposing private state through getters (breaking encapsulation) or duplicating the state externally (coupling the caretaker to the originator's internals). Memento lets the originator create an opaque token that captures its state, which can be stored and returned later to restore the originator without any external code needing to understand the token's contents.

=== "Question 2"
    Name a real-world example of Memento in C++ standard library or embedded systems.

=== "Answer 2"
    `std::regex_iterator` and `std::sregex_token_iterator` carry iterator state (position in the string) that can be copied — each copy is a memento of the traversal position. In embedded systems, a non-volatile memory checkpointing system saves a `struct` of register values and state machine flags to flash at safe points; restoring from this checkpoint is the Memento restore operation.

## :material-check-circle: Summary

- Memento captures an object's internal state in an opaque token, enabling undo and rollback without exposing implementation details.
- Only the Originator should create and restore from Mementos; the Caretaker stores them blindly.
- Use value semantics (structs with no pointers) for Memento state to avoid shallow-copy bugs.
- Cap the undo history stack to prevent unbounded memory growth; discard old snapshots when the limit is reached.
- **C++ tip:** In C++, a Memento can be as simple as a `std::optional<State>` data member on the Originator — no extra class needed when state is a plain value type. For complex state, aggregate all saveable fields into a `struct` and `std::stack<StateSnapshot>` in the Caretaker.
