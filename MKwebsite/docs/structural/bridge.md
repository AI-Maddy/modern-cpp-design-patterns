# :material-bridge: Bridge

<div class="grid cards" markdown>
- :material-lightbulb-on: **Intuition** — Separate what something does (abstraction) from how it does it (implementation) so both can change independently
- :material-vector-polyline: **Structure** — Abstraction holds a pointer to an Implementor interface; RefinedAbstraction and ConcreteImplementors vary independently
- :material-alert: **Pitfall** — Premature bridging adds indirection without benefit; only bridge when both dimensions genuinely need to vary
- :material-check-circle: **Use When** — You need to extend a class in two independent dimensions without creating an exponential subclass hierarchy
</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    The Bridge pattern decouples an abstraction from its implementation by placing them in separate class hierarchies connected by composition. Changes to the implementation do not require changes to the abstraction and vice versa. This avoids the cartesian-product class explosion that occurs when you try to subclass every combination of two orthogonal dimensions.

!!! success "Real-World Analogy"
    A universal remote control (the abstraction) and a TV (the implementation). The remote's buttons define the abstract interface — volume up, channel change. The TV's internal electronics are the concrete implementation. You can replace the TV with a different brand (swap the implementation) or upgrade to a new remote with extra buttons (refine the abstraction) without rewriting either side.

## :material-vector-polyline: Structure

```mermaid
classDiagram
    class Abstraction {
        #impl: Implementor
        +operation()
    }
    class RefinedAbstraction {
        +operation()
    }
    class Implementor {
        <<interface>>
        +operationImpl()
    }
    class ConcreteImplementorA {
        +operationImpl()
    }
    class ConcreteImplementorB {
        +operationImpl()
    }

    Abstraction o-- Implementor : has-a
    Abstraction <|-- RefinedAbstraction
    Implementor <|.. ConcreteImplementorA
    Implementor <|.. ConcreteImplementorB
```

## :material-book-open-variant: Pattern Analysis

### What This Pattern Does
The Bridge pattern here decouples the abstraction (`Engine`) from its implementation (the `std::variant<Ready, Busy>` mode state machine) so that the two can vary independently. `Engine::apply` is the single bridge method: it dispatches a string command to the current mode variant, delegating state transitions and work-counting to whichever mode (`Ready` or `Busy`) is active, without the caller ever interacting with the variant directly.

### What to Test & How
- Verify the `Ready{}` → `Busy{}` → `Ready{}` state bridge transitions triggered by `"start"` and `"stop"` commands, using `std::holds_alternative`.
- Verify that work counting (`handled++`) is delegated only to the `Busy` side of the bridge — calling `"work"` while in `Ready{}` must leave `handled` at `0`.
- Verify that repeated `"start"` calls on an already-`Busy` engine do not corrupt the bridge state or double-count subsequent work.
- Verify multi-cycle accumulation: two separate `start→work*N→stop` cycles correctly sum into `handled`.
- Verify that unrecognized commands (`""`, `"bridge"`) pass through the bridge without altering either abstraction or implementation state.
- Testing approach: direct in-process `Engine` construction and `apply` calls; assert `engine.handled` and `std::holds_alternative<T>(engine.mode)` after each step; stdout capture to confirm `[BRIDGE_PATTERN] handled=2`.

### How the Test Cases Were Developed
TC-01 maps the canonical four-command sequence that appears in `main`, providing a baseline for the bridge's full round-trip. TC-02 isolates the `Ready`-state guard to verify the bridge correctly withholds work-counting when the implementation is not ready. TC-03 probes idempotency of `"start"`, ensuring the bridge does not accumulate extra state on duplicate activations. TC-04 and the edge case for double-`"stop"` confirm that both sides of the bridge handle no-op transitions gracefully. TC-06 chains two full cycles to verify the bridge's implementation (the variant) retains accumulated extrinsic state across repeated activations.

## :material-code-tags: Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Bridge Pattern baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace bridge_pattern {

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

    }  // namespace bridge_pattern

    int main() {
        using namespace bridge_pattern;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[BRIDGE_PATTERN] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Bridge Pattern example: Scenario 1.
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

        std::cout << "Bridge Pattern | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Bridge Pattern example: Scenario 2.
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

        std::cout << "Bridge Pattern | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Bridge Pattern example: Scenario 3.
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

        std::cout << "Bridge Pattern | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Bridge Pattern example: Scenario 4.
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

        std::cout << "Bridge Pattern | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Bridge Pattern example: Scenario 5.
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

        std::cout << "Bridge Pattern | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **Premature bridging:** Introducing Bridge when only one dimension varies leads to unnecessary indirection — wait until both dimensions actually need to evolve independently.
    - **Tight coupling through the bridge:** If the Abstraction calls Implementor methods in a sequence that assumes a specific implementation, you have not truly decoupled them.
    - **Forgetting to inject the implementor:** Constructing the concrete implementor inside the abstraction defeats the entire purpose; always inject it via constructor or setter.

!!! danger "Anti-Pattern"
    Creating a Bridge where both hierarchies are concrete and never actually extended. If neither side varies independently in practice, you have added two class hierarchies and a pointer indirection for zero design benefit — this is over-engineering.

## :material-flask: Test Plan

## Overview
Demonstrates the Bridge Pattern using an `Engine` struct that decouples state management from operations via a `std::variant`-based `Mode` type (`Ready`/`Busy`). The engine transitions modes in response to string commands and tallies work units processed only in the `Busy` state.

## Unit Under Test
- **File:** `bridge-pattern.cpp`
- **Pattern:** Bridge
- **Key Types/Functions:** `Engine`, `Mode`, `Ready`, `Busy`, `Engine::apply`

## Test Cases

### TC-01: Normal operation — start, work twice, stop produces handled=2
- **Given:** A default-constructed `Engine` with `mode=Ready{}` and `handled=0`
- **When:** `apply` is called in sequence with `"start"`, `"work"`, `"work"`, `"stop"`
- **Then:** `engine.handled` equals `2` and `engine.mode` holds `Ready{}`

### TC-02: Work is ignored when engine has not been started
- **Given:** A freshly constructed `Engine` (mode is `Ready{}`)
- **When:** `apply("work")` is called without a prior `apply("start")`
- **Then:** `engine.handled` remains `0`

### TC-03: Repeated start calls are idempotent
- **Given:** An `Engine` already in `Busy{}` state after `apply("start")`
- **When:** `apply("start")` is called again, then `apply("work")`
- **Then:** `engine.handled` equals `1` (the second `"start"` has no extra effect on work counting)

### TC-04: Stop without prior start leaves engine in Ready state
- **Given:** A default-constructed `Engine` with `mode=Ready{}`
- **When:** `apply("stop")` is called
- **Then:** `engine.mode` holds `Ready{}` and `engine.handled` is `0`

### TC-05: Unrecognized operation string has no effect
- **Given:** An `Engine` in any state
- **When:** `apply("bridge")` or `apply("")` is called
- **Then:** Neither `mode` nor `handled` changes

### TC-06: Multiple start/work/stop cycles accumulate correctly
- **Given:** A default-constructed `Engine`
- **When:** The sequence `"start","work","stop","start","work","work","stop"` is applied
- **Then:** `engine.handled` equals `3`

## Edge Cases
- Empty string `""` as the operation must not panic or alter state.
- Mixed-case operations like `"Start"` are not recognized and must be treated as no-ops.
- The `handled` counter is initialized to `0` and must never become negative.
- Calling `apply` with `"stop"` while already in `Ready{}` must not cause errors.

## Expected Outputs / Assertions
- Stdout line: `[BRIDGE_PATTERN] handled=2`
- `engine.handled == 2` after the canonical four-op sequence `{"start","work","work","stop"}`
- `std::holds_alternative<Ready>(engine.mode) == true` after `"stop"`
- `std::holds_alternative<Busy>(engine.mode) == true` after `"start"`
- `engine.handled == 0` when only `"start"` followed by `"stop"` is applied

## :material-help-circle: Flashcards

???+ question "What is the Bridge pattern?"
    Bridge decouples an abstraction from its implementation by placing them in separate class hierarchies and connecting them through composition. This lets both hierarchies vary independently without requiring a combinatorial explosion of subclasses.

???+ question "When should you use Bridge?"
    Use Bridge when a class has two orthogonal dimensions of variation (e.g., shape + rendering API, or device + OS driver), and you need to extend each dimension independently. Also use it when you want to switch implementations at runtime or hide implementation details from clients entirely.

???+ question "What are the key participants in Bridge?"
    - **Abstraction:** Defines the high-level interface and holds a reference to an Implementor.
    - **RefinedAbstraction:** Extends Abstraction with additional operations.
    - **Implementor:** Defines the lower-level interface the Abstraction delegates to.
    - **ConcreteImplementor:** Provides a specific platform or algorithm implementation.

???+ question "How does Bridge differ from Adapter?"
    Adapter is used after the fact to make two incompatible existing interfaces work together — it is a compatibility shim. Bridge is designed upfront to keep two hierarchies independent and extensible — it is an architectural separation. Adapter solves a compatibility problem; Bridge prevents a design coupling problem.

## :material-clipboard-check: Self Test

=== "Question 1"
    What problem does the Bridge pattern solve?

=== "Answer 1"
    Bridge solves the subclass explosion problem that occurs when a class needs to vary along two independent dimensions. Without Bridge, supporting M abstractions and N implementations requires M×N subclasses. With Bridge, you only need M + N classes — the two hierarchies are connected by composition, not inheritance.

=== "Question 2"
    Name a real-world example of Bridge in the C++ standard library or embedded systems.

=== "Answer 2"
    The C++ I/O streams library is a classic example: `std::ostream` (abstraction) is decoupled from `std::streambuf` (implementor). You can combine any `ostream`-derived class (e.g., `ofstream`, `ostringstream`) with any `streambuf`-derived class. In embedded systems, a display driver framework that separates the drawing API (Abstraction) from the underlying framebuffer or SPI panel protocol (Implementor) follows the Bridge pattern.

## :material-check-circle: Summary

- Bridge prevents class hierarchy explosion when a type varies along two independent dimensions.
- The key mechanism is composition over inheritance: the Abstraction holds a pointer to the Implementor interface.
- Implementations can be swapped at runtime by replacing the Implementor reference, enabling strategy-like flexibility.
- Unlike Adapter, Bridge is a proactive design decision made before code is written, not a retrofit.
- **C++ tip:** In modern C++, the Implementor pointer is best held as `std::unique_ptr<Implementor>` for single ownership, or `std::shared_ptr<Implementor>` when multiple Abstraction instances may share a single implementation — for example, multiple GUI widgets sharing a single rendering backend.
