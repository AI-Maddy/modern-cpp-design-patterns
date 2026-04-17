# :material-door-open: Facade

<div class="grid cards" markdown>
- :material-lightbulb-on: **Intuition** — Provide a single, simple front door into a complex subsystem so clients never deal with its internals
- :material-vector-polyline: **Structure** — A Facade class exposes a few high-level methods and coordinates calls to multiple Subsystem classes
- :material-alert: **Pitfall** — A Facade that becomes the only way to access the subsystem limits power users; always let clients bypass it when needed
- :material-check-circle: **Use When** — Clients need a simple interface to a complex body of code and do not need full subsystem control
</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    The Facade pattern wraps a complex subsystem of classes behind a single, simplified interface. It does not hide the subsystem — sophisticated clients can still go around it — but it gives most clients a convenient entry point that handles the coordination, sequencing, and configuration they would otherwise have to do themselves.

!!! success "Real-World Analogy"
    A hotel concierge: booking a restaurant, arranging a taxi, and ordering room service each involves a different internal department (restaurant reservations, transport, kitchen). The concierge is the Facade — one phone call to them triggers the right coordination across all subsystems without the guest needing to know which department handles what.

## :material-vector-polyline: Structure

```mermaid
classDiagram
    class Client {
        +doSomething()
    }
    class Facade {
        -subsystemA: SubsystemA
        -subsystemB: SubsystemB
        -subsystemC: SubsystemC
        +operation()
    }
    class SubsystemA {
        +operationA()
    }
    class SubsystemB {
        +operationB()
    }
    class SubsystemC {
        +operationC()
    }

    Client --> Facade : uses
    Facade --> SubsystemA : delegates
    Facade --> SubsystemB : delegates
    Facade --> SubsystemC : delegates
```

## :material-book-open-variant: Pattern Analysis

### What This Pattern Does
The Facade pattern here provides a single simplified entry point — `Engine::apply` — that hides the complexity of the `std::variant<Ready, Busy>` mode state machine from callers. Clients submit plain string commands (`"start"`, `"work"`, `"stop"`) to the facade without ever touching the variant types, the `std::holds_alternative` checks, or the `handled` increment logic directly. The facade orchestrates the underlying subsystem and silently filters out requests (like `"work"` in `Ready{}` state) that the subsystem is not ready to handle.

### What to Test & How
- Verify that the facade correctly routes `"start"` to transition the subsystem to `Busy{}`.
- Verify that the facade routes `"work"` to increment `handled` only while the subsystem is in `Busy{}`.
- Verify that the facade routes `"stop"` to return the subsystem to `Ready{}`.
- Verify that the facade silently absorbs `"work"` when the subsystem is in `Ready{}` — the facade does not propagate premature requests.
- Verify that unrecognized commands passed to the facade leave subsystem state unchanged — the facade acts as a filter.
- Verify multi-cycle accumulation across two facade open/close sequences.
- Testing approach: in-process `Engine` construction; observe `engine.handled` and `std::holds_alternative` after each `apply` call; stdout capture to confirm `[FACADE_PATTERN] handled=2`.

### How the Test Cases Were Developed
TC-01 maps the canonical `main` sequence through the facade to confirm correct end-to-end handling. TC-02 tests the facade's filtering role: `"work"` while idle must be silently absorbed without the caller being aware of the rejection. TC-03 and TC-04 verify that the facade correctly triggers the two subsystem state transitions (`Ready→Busy` and `Busy→Ready`). TC-05 verifies the facade's unknown-command filter. TC-06 validates multi-cycle accumulation to confirm the facade does not reset the subsystem's extrinsic `handled` count between open/close cycles.

## :material-code-tags: Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Facade Pattern baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace facade_pattern {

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

    }  // namespace facade_pattern

    int main() {
        using namespace facade_pattern;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[FACADE_PATTERN] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Facade Pattern example: Scenario 1.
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

        std::cout << "Facade Pattern | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Facade Pattern example: Scenario 2.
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

        std::cout << "Facade Pattern | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Facade Pattern example: Scenario 3.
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

        std::cout << "Facade Pattern | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Facade Pattern example: Scenario 4.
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

        std::cout << "Facade Pattern | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Facade Pattern example: Scenario 5.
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

        std::cout << "Facade Pattern | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **God Facade:** Adding too many responsibilities to the Facade turns it into a monolithic class that is hard to test and maintain — it should coordinate, not implement.
    - **Hiding necessary complexity:** If advanced clients need fine-grained control, a Facade-only interface forces them to work around it, leading to hacks. Keep the subsystem accessible.
    - **Coupling the Facade to subsystem internals:** If the Facade knows about the concrete types deep inside the subsystem, changes to subsystem internals break the Facade — use interfaces to decouple.

!!! danger "Anti-Pattern"
    Using Facade as a long-term patch over a poorly designed subsystem instead of improving the subsystem itself. A Facade should make a good subsystem easy to use, not compensate for a broken one. If the subsystem is wrong, fix it — the Facade will still be wrong.

## :material-flask: Test Plan

## Overview
Demonstrates the Facade Pattern using an `Engine` struct that hides the complexity of a `std::variant`-based mode state machine (`Ready`/`Busy`) behind a single `apply` interface. Clients drive the engine with simple string commands without needing to manipulate the variant directly.

## Unit Under Test
- **File:** `facade-pattern.cpp`
- **Pattern:** Facade
- **Key Types/Functions:** `Engine`, `Mode`, `Ready`, `Busy`, `Engine::apply`

## Test Cases

### TC-01: Normal operation — start, work twice, stop produces handled=2
- **Given:** A default-constructed `Engine` with `mode=Ready{}` and `handled=0`
- **When:** `apply("start")`, `apply("work")`, `apply("work")`, `apply("stop")` are called in sequence
- **Then:** `engine.handled` equals `2` and `engine.mode` holds `Ready{}`

### TC-02: Work is hidden/ignored when facade is not started
- **Given:** `Engine` in `Ready{}` (the facade is idle)
- **When:** `apply("work")` is called
- **Then:** `engine.handled` remains `0`; the facade silently filters the request

### TC-03: Facade's "start" command triggers subsystem Busy state
- **Given:** A default-constructed `Engine`
- **When:** `apply("start")` is called
- **Then:** `std::holds_alternative<Busy>(engine.mode)` is `true`

### TC-04: Facade's "stop" command returns subsystem to Ready state
- **Given:** `Engine` in `Busy{}` state
- **When:** `apply("stop")` is called
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is `true`

### TC-05: Unknown command passed through facade has no visible effect
- **Given:** `Engine` in any state
- **When:** `apply("reset")` or `apply("")` is called
- **Then:** Neither `mode` nor `handled` changes

### TC-06: Multiple start/work/stop cycles accumulate total correctly
- **Given:** A default-constructed `Engine`
- **When:** Sequence `"start","work","stop","start","work","work","stop"` is applied via facade
- **Then:** `engine.handled` equals `3`

## Edge Cases
- Empty `string_view` `""` must not cause a crash or undefined behavior.
- The facade must not expose the variant internals; callers only see `apply`.
- Calling `apply("stop")` on an already-stopped engine is idempotent.
- Case-sensitive comparisons mean `"Start"` and `"WORK"` are unrecognized by the facade.

## Expected Outputs / Assertions
- Stdout line: `[FACADE_PATTERN] handled=2`
- `engine.handled == 2` after canonical sequence `{"start","work","work","stop"}`
- `std::holds_alternative<Busy>(engine.mode) == true` after `"start"`
- `std::holds_alternative<Ready>(engine.mode) == true` after `"stop"`
- `engine.handled == 0` when `"work"` is submitted without a preceding `"start"`

## :material-help-circle: Flashcards

???+ question "What is the Facade pattern?"
    Facade provides a simplified, unified interface to a set of interfaces in a subsystem. It defines a higher-level interface that makes the subsystem easier to use by reducing the number of objects clients interact with and the complexity of interactions between them.

???+ question "When should you use Facade?"
    Use Facade when a subsystem is complex and most clients only need a small subset of its functionality; when you want to layer a subsystem and provide well-defined entry points at each layer; or when you have many dependencies between clients and implementation classes that increase coupling.

???+ question "What are the key participants in Facade?"
    - **Facade:** Knows which subsystem classes are responsible for a request and delegates client requests to the appropriate subsystem objects.
    - **Subsystem classes:** Implement subsystem functionality. They have no reference to the Facade and handle the actual work.
    - **Client:** Communicates with the subsystem through the Facade, not directly with subsystem classes.

???+ question "How does Facade differ from Adapter?"
    Adapter changes the interface of an existing object to match what the client expects — it is about making things compatible. Facade defines a new, simplified interface over a whole subsystem — it is about making things easier. Adapter works with one object; Facade coordinates many.

## :material-clipboard-check: Self Test

=== "Question 1"
    What problem does the Facade pattern solve?

=== "Answer 1"
    Facade solves the problem of a complex subsystem that requires clients to know and coordinate many classes. By providing a single simplified interface, it reduces client complexity, lowers the learning curve, and decouples clients from subsystem internals — changes inside the subsystem do not require changes in client code as long as the Facade interface stays stable.

=== "Question 2"
    Name a real-world example of Facade in the C++ standard library or embedded systems.

=== "Answer 2"
    The POSIX `system()` call is a classic Facade: one call to run a shell command hides the complexity of `fork()`, `exec()`, signal handling, and `waitpid()`. In embedded systems, a BSP (Board Support Package) initialization function like `Board_Init()` that configures clocks, GPIO, UART, and interrupts in the correct order is a Facade over the low-level HAL subsystems.

## :material-check-circle: Summary

- Facade reduces coupling between clients and a complex subsystem by providing a stable, simplified interface.
- The subsystem remains fully accessible for power users who need fine-grained control — Facade does not restrict access, it just provides a shortcut.
- A Facade should coordinate and delegate, not implement business logic itself.
- Facades are excellent for defining layer boundaries in a large system (e.g., a "network layer facade" that coordinates sockets, serialization, and retry logic).
- **C++ tip:** In C++, a Facade is often implemented as a free-function API in a namespace (e.g., `network::sendMessage(msg)`) rather than a class, providing the same simplification without the overhead of an object that has no real state of its own.
