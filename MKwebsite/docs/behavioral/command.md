# :material-play-box: Command

<div class="grid cards" markdown>

- :material-lightbulb-on: **Intuition** — Wrap a request as an object so it can be stored, queued, undone, or replayed.
- :material-vector-polyline: **Structure** — Invoker holds a Command interface; ConcreteCommand binds an action to its Receiver.
- :material-alert: **Pitfall** — Storing commands for undo without capping history leads to unbounded memory growth.
- :material-check-circle: **Use When** — You need undo/redo, transactional rollback, operation queuing, or macro recording.

</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    The Command pattern encapsulates a request as a standalone object, separating the act of issuing a request from knowing how to carry it out. This makes requests first-class values that can be passed around, stored in queues, logged to disk, or reversed by executing an inverse operation.

!!! success "Real-World Analogy"
    Think of a restaurant order slip. A waiter (Invoker) writes down the customer's order (Command object) and hands it to the kitchen (Receiver). The slip captures everything needed to prepare the dish — the kitchen doesn't need to know which table ordered it. The slip can also be cancelled (undo) or duplicated for a repeat order.

## :material-vector-polyline: Structure

```mermaid
classDiagram
    class Invoker {
        -command: Command
        +setCommand(Command) void
        +executeCommand() void
    }
    class Command {
        <<interface>>
        +execute() void
        +undo() void
    }
    class ConcreteCommand {
        -receiver: Receiver
        -prevState: State
        +execute() void
        +undo() void
    }
    class Receiver {
        +action() void
    }

    Invoker --> Command
    Command <|-- ConcreteCommand
    ConcreteCommand --> Receiver
```

## :material-book-open-variant: Pattern Analysis

### What This Pattern Does
The Command pattern is demonstrated by an `Engine` struct where each string passed to `apply` represents a discrete command object: "start" and "stop" are mode-switching commands that change `Engine::mode` between `Ready` and `Busy`, and "work" is an execution command that increments `Engine::handled` only when the engine is in the `Busy` state. The commands are decoupled from the receiver's internal logic — the caller simply issues a string command without knowing how the engine processes it.

### What to Test & How
- Verify the canonical command sequence `{start, work, work, stop}` leaves `handled == 2` and mode `Ready` — in-process field inspection after sequential `apply` calls.
- Verify the initial state: `Engine` constructed with no commands applied has `holds_alternative<Ready>` true and `handled == 0`.
- Verify the guard: dispatching the "work" command while in `Ready` state does not increment `handled` — the Busy-state guard condition must reject the command.
- Verify each mode-switching command individually: "start" transitions to `Busy`, "stop" transitions back to `Ready` — inspect `holds_alternative` after each single command.
- Verify counter accumulation: issuing N "work" commands while `Busy` gives `handled == N` — test with N=5.
- Verify unrecognised command strings are silently ignored — inspect mode and `handled` unchanged after `apply("pause")`.
- Capture stdout and assert the exact line `[COMMAND_PATTERN] handled=2`.

### How the Test Cases Were Developed
TC-01 is the canonical scenario from `main()`; it forms the primary regression for all four commands working together. TC-02 establishes the zero-argument construction invariant and acts as a baseline for all subsequent state assertions. TC-03 is derived from the `holds_alternative<Busy>` guard: the simplest command sequence that exercises the false branch is a single "work" command before any "start". TC-04 and TC-05 decompose the full sequence into atomic single-command checks so a regression in either transition is immediately localised. TC-06 tests accumulation beyond 2 to confirm the counter is unbounded. TC-07 targets the implicit no-match arm by supplying a command string ("pause") that exists in no branch of `apply`.

## :material-code-tags: Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Command Pattern baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace command_pattern {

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

    }  // namespace command_pattern

    int main() {
        using namespace command_pattern;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[COMMAND_PATTERN] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Command Pattern example: Scenario 1.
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

        std::cout << "Command Pattern | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Command Pattern example: Scenario 2.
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

        std::cout << "Command Pattern | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Command Pattern example: Scenario 3.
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

        std::cout << "Command Pattern | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Command Pattern example: Scenario 4.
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

        std::cout << "Command Pattern | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Command Pattern example: Scenario 5.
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

        std::cout << "Command Pattern | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **Unbounded history**: Storing every executed command for undo without a maximum history size leads to memory exhaustion in long-running applications.
    - **Non-invertible commands**: Designing commands without a proper `undo()` operation (or making it a no-op) silently breaks undo functionality — every command that changes state must define its inverse.
    - **Command proliferation**: Creating a separate class for every trivial action produces an explosion of tiny classes; prefer grouping related operations or using lambdas captured in a generic `FunctionCommand` wrapper.

!!! danger "Anti-Pattern"
    Embedding business logic directly inside `execute()` rather than delegating to the Receiver couples the command to the implementation. Commands should be thin dispatchers — all real work happens in the Receiver so it can be tested independently and reused.

## :material-flask: Test Plan

## Overview
Demonstrates the Command pattern using an `Engine` struct that holds a `std::variant<Ready, Busy>` mode and dispatches string-based operation commands, incrementing a `handled` counter only when a "work" command is issued while the engine is in the `Busy` state.

## Unit Under Test
- **File:** `command-pattern.cpp`
- **Pattern:** Command
- **Key Types/Functions:** `Engine`, `Ready`, `Busy`, `Mode`, `Engine::apply`

## Test Cases

### TC-01: Canonical start-work-work-stop sequence produces handled=2
- **Given:** A default-constructed `Engine` (mode=Ready, handled=0)
- **When:** `apply` is called with `{"start", "work", "work", "stop"}`
- **Then:** `engine.handled == 2` and mode is `Ready`

### TC-02: Engine initialises in Ready state with zero handled count
- **Given:** A freshly constructed `Engine`
- **When:** No operations are applied
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is true and `engine.handled == 0`

### TC-03: "work" command without prior "start" does not count
- **Given:** An `Engine` in `Ready` state
- **When:** `apply("work")` is called
- **Then:** `engine.handled` remains 0

### TC-04: "start" command transitions mode to Busy
- **Given:** An `Engine` in `Ready` state
- **When:** `apply("start")` is called
- **Then:** `std::holds_alternative<Busy>(engine.mode)` is true

### TC-05: "stop" command transitions mode back to Ready
- **Given:** An `Engine` in `Busy` state
- **When:** `apply("stop")` is called
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is true

### TC-06: Multiple "work" commands accumulate in handled
- **Given:** An `Engine` after `apply("start")`
- **When:** `apply("work")` is called N times
- **Then:** `engine.handled == N`

### TC-07: Unrecognised command string has no effect on mode or handled
- **Given:** An `Engine` in `Busy` state with `handled == 1`
- **When:** `apply("pause")` is called
- **Then:** Mode remains `Busy` and `handled` remains 1

### TC-08: Printed output matches expected tag and count
- **Given:** The standard `main()` sequence executes
- **When:** The program runs to completion
- **Then:** stdout contains exactly `[COMMAND_PATTERN] handled=2`

## Edge Cases
- Double "start" without intervening "stop" leaves engine Busy (idempotent)
- "stop" on an already-Ready engine leaves it Ready (no-op)
- Empty string `""` passed to `apply` does not match any branch
- Alternating start/stop cycles reset and re-accumulate `handled` independently

## Expected Outputs / Assertions
- `engine.handled == 2` after the canonical four-operation sequence
- `std::holds_alternative<Ready>(engine.mode)` is true after final "stop"
- stdout line: `[COMMAND_PATTERN] handled=2\n`
- `engine.handled == 0` immediately after construction

## :material-help-circle: Flashcards

???+ question "What is the Command pattern?"
    A behavioral pattern that encapsulates a request as an object, separating the object that invokes the operation from the object that knows how to perform it. This enables parameterization, queuing, logging, and undoable operations.

???+ question "When should you use Command?"
    Use Command when you need to parameterize objects with operations (e.g., menu items or toolbar buttons), implement undo/redo stacks, build transactional systems where operations must be rolled back, or queue and schedule operations for later execution.

???+ question "What are the key participants in Command?"
    - **Command**: Interface declaring `execute()` (and optionally `undo()`).
    - **ConcreteCommand**: Implements the command by binding a specific action to a Receiver.
    - **Invoker**: Asks the command to carry out the request; can store commands for later.
    - **Receiver**: Knows how to perform the operations associated with carrying out the request.
    - **Client**: Creates the ConcreteCommand and sets its Receiver.

???+ question "How does Command differ from Strategy?"
    Both encapsulate behavior as objects, but their intent differs. Strategy encapsulates an **algorithm** that can be swapped to change how a computation is done. Command encapsulates a **request** (with a specific target) to enable queuing, logging, and undo. A Command tends to be short-lived and tied to a particular action on a receiver; a Strategy is a long-lived policy.

## :material-clipboard-check: Self Test

=== "Question 1"
    What problem does the Command pattern solve?

=== "Answer 1"
    Command solves the problem of coupling the object that triggers an action to the object that performs it. By wrapping the request in a Command object, the invoker doesn't need to know anything about the receiver or the operation. This enables deferred execution, undo/redo, logging, and composing sequences of operations into macros.

=== "Question 2"
    Name a real-world example of Command in C++ standard library or embedded systems.

=== "Answer 2"
    `std::function` is essentially a type-erased Command object — it wraps any callable (function, lambda, functor) so it can be stored, passed, and invoked later. In embedded systems, command queues (often implemented as ring buffers of function pointers or `std::function` objects) feed work to a processing loop, decoupling interrupt handlers from application logic.

## :material-check-circle: Summary

- Command encapsulates a request as an object, decoupling the invoker from the receiver.
- The pattern naturally supports undo/redo by storing the inverse operation alongside the forward action.
- Prefer a generic command wrapper (e.g., `std::function<void()>`) over a class hierarchy when undo is not required and the only need is deferred or queued execution.
- Keep commands thin: all real work belongs in the Receiver, not in `execute()`.
- **C++ tip:** `std::packaged_task` and `std::function` together implement the Command pattern for asynchronous work — `std::packaged_task` captures the callable (command) and its result can be retrieved via `std::future` by the invoker, cleanly separating submission from execution.
