# :material-link-variant: Chain of Responsibility

<div class="grid cards" markdown>

- :material-lightbulb-on: **Intuition** — Pass a request down a handler chain; each handler either processes it or forwards it.
- :material-vector-polyline: **Structure** — Handlers form a linked chain; each holds a reference to the next handler.
- :material-alert: **Pitfall** — A request can fall off the end of the chain with no handler acting on it.
- :material-check-circle: **Use When** — The handler for a request is not known until runtime, or multiple objects may handle it.

</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    Chain of Responsibility decouples the sender of a request from its receiver by giving more than one handler a chance to process the request. Each handler in the chain decides independently whether to handle the request or pass it to the next handler, eliminating the need for the sender to know which handler will ultimately act.

!!! success "Real-World Analogy"
    Think of an expense approval chain in a company: a team lead can approve expenses up to $500, a manager up to $5,000, and the CFO handles anything above that. An employee submits the expense without needing to know who will approve it — the request simply travels up the hierarchy until someone accepts responsibility.

## :material-vector-polyline: Structure

```mermaid
classDiagram
    class Client
    class Handler {
        <<interface>>
        +setNext(Handler) Handler
        +handle(request) void
    }
    class ConcreteHandler1 {
        -next: Handler
        +handle(request) void
    }
    class ConcreteHandler2 {
        -next: Handler
        +handle(request) void
    }
    class ConcreteHandler3 {
        -next: Handler
        +handle(request) void
    }

    Client --> Handler
    Handler <|-- ConcreteHandler1
    Handler <|-- ConcreteHandler2
    Handler <|-- ConcreteHandler3
    ConcreteHandler1 --> ConcreteHandler2 : next
    ConcreteHandler2 --> ConcreteHandler3 : next
```

## :material-book-open-variant: Pattern Analysis

### What This Pattern Does
The Chain of Responsibility pattern is demonstrated here by an `Engine` struct that passes each string operation through a conditional chain: when the operation is "start" the engine transitions its `std::variant<Ready, Busy>` mode to `Busy`; when it is "work" and the mode holds `Busy`, the `handled` counter is incremented; when it is "stop" the mode reverts to `Ready`. Each handler in the chain either acts on the operation or silently passes it on, with no single caller needing to know which handler will accept responsibility.

### What to Test & How
- Verify the canonical four-operation sequence `{start, work, work, stop}` yields `handled == 2` and final mode `Ready` — direct in-process field inspection after calling `apply` in sequence.
- Verify the initial state invariant: a freshly constructed `Engine` has `holds_alternative<Ready>` true and `handled == 0` — inspect fields with no `apply` calls.
- Verify the guard condition: calling `apply("work")` while in `Ready` state leaves `handled` unchanged — inspect `handled` before and after.
- Verify each individual state transition: `apply("start")` sets mode to `Busy`; `apply("stop")` restores it to `Ready` — inspect `holds_alternative` after each single call.
- Verify accumulation: N consecutive `apply("work")` calls while `Busy` give `handled == N` — use a loop of 5 calls and assert `handled == 5`.
- Verify no-op behaviour for unrecognised strings — inspect mode and `handled` remain unchanged.
- Capture stdout and assert the exact line `[CHAIN_OF_RESPONSIBILITY_PATTERN] handled=2`.

### How the Test Cases Were Developed
TC-01 was taken directly from the `main()` canonical sequence; it exercises every handler in the chain in order. TC-02 establishes the construction invariant before any operations touch the chain. TC-03 was derived by mapping the guard condition `holds_alternative<Busy>` to the branch that must *not* fire — a "work" before "start" is the minimal falsification. TC-04 and TC-05 isolate each individual state-transition branch so that a broken Ready→Busy or Busy→Ready transition cannot hide inside the full sequence. TC-06 probes the counter accumulation boundary (N=5) to confirm the increment is not clamped. TC-07 covers the implicit default/fallthrough arm of the chain that silently ignores unknown operations.

## :material-code-tags: Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Chain Of Responsibility Pattern baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace chain_of_responsibility_pattern {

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

    }  // namespace chain_of_responsibility_pattern

    int main() {
        using namespace chain_of_responsibility_pattern;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[CHAIN_OF_RESPONSIBILITY_PATTERN] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Chain Of Responsibility Pattern example: Scenario 1.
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

        std::cout << "Chain Of Responsibility Pattern | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Chain Of Responsibility Pattern example: Scenario 2.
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

        std::cout << "Chain Of Responsibility Pattern | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Chain Of Responsibility Pattern example: Scenario 3.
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

        std::cout << "Chain Of Responsibility Pattern | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Chain Of Responsibility Pattern example: Scenario 4.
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

        std::cout << "Chain Of Responsibility Pattern | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Chain Of Responsibility Pattern example: Scenario 5.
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

        std::cout << "Chain Of Responsibility Pattern | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **Unhandled requests**: Forgetting to add a default/fallback handler at the end of the chain means requests can silently vanish with no error.
    - **Chain too long**: Building excessively deep handler chains increases latency and makes debugging difficult — prefer flat chains with clear priorities.
    - **Shared mutable state**: Handlers that mutate shared state (rather than working only on the request) introduce hidden coupling that undermines the pattern's loose-coupling goal.

!!! danger "Anti-Pattern"
    Using Chain of Responsibility when there is always exactly one handler is an anti-pattern — a simple `if/else if` or a dispatch table (`std::unordered_map<std::string, Handler>`) is far clearer and avoids unnecessary indirection.

## :material-flask: Test Plan

## Overview
Demonstrates the Chain of Responsibility pattern using an `Engine` struct that holds a `std::variant<Ready, Busy>` mode and processes a sequence of string operations, counting only "work" operations received while the engine is in the `Busy` state.

## Unit Under Test
- **File:** `chain-of-responsibility-pattern.cpp`
- **Pattern:** Chain of Responsibility
- **Key Types/Functions:** `Engine`, `Ready`, `Busy`, `Mode`, `Engine::apply`

## Test Cases

### TC-01: Full start-work-work-stop sequence produces handled=2
- **Given:** A default-constructed `Engine` (mode=Ready, handled=0)
- **When:** `apply` is called with the sequence `{"start", "work", "work", "stop"}`
- **Then:** `engine.handled` equals 2 and `engine.mode` holds `Ready`

### TC-02: Initial state is Ready and handled is zero
- **Given:** A freshly constructed `Engine`
- **When:** No operations are applied
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is true and `engine.handled == 0`

### TC-03: "work" before "start" does not increment handled
- **Given:** A default-constructed `Engine` in `Ready` state
- **When:** `apply("work")` is called without a prior `apply("start")`
- **Then:** `engine.handled` remains 0 because the guard `holds_alternative<Busy>` is false

### TC-04: "start" transitions mode to Busy
- **Given:** A default-constructed `Engine` in `Ready` state
- **When:** `apply("start")` is called
- **Then:** `std::holds_alternative<Busy>(engine.mode)` is true

### TC-05: "stop" after "start" transitions mode back to Ready
- **Given:** An `Engine` that has received `apply("start")` and is in `Busy` state
- **When:** `apply("stop")` is called
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is true

### TC-06: Multiple consecutive "work" calls while Busy accumulate correctly
- **Given:** An `Engine` that received `apply("start")`
- **When:** `apply("work")` is called five times before `apply("stop")`
- **Then:** `engine.handled` equals 5

### TC-07: Unknown operation string is silently ignored
- **Given:** An `Engine` in `Busy` state
- **When:** `apply("unknown")` is called
- **Then:** Mode remains `Busy` and `engine.handled` is unchanged

### TC-08: Printed output matches expected tag and count
- **Given:** The standard `main()` sequence is executed
- **When:** The program runs to completion
- **Then:** stdout contains exactly `[CHAIN_OF_RESPONSIBILITY_PATTERN] handled=2`

## Edge Cases
- Calling `apply("stop")` on an already-Ready engine should be a no-op with no state change
- Calling `apply("start")` on an already-Busy engine leaves it Busy (double-start)
- Empty operation string `""` does not match any branch and leaves state unchanged
- Repeated start/stop cycles should correctly reset and re-accumulate `handled`

## Expected Outputs / Assertions
- `engine.handled == 2` after the canonical four-operation sequence
- `std::holds_alternative<Ready>(engine.mode)` is true after final "stop"
- stdout line: `[CHAIN_OF_RESPONSIBILITY_PATTERN] handled=2\n`
- `engine.handled == 0` after construction with no operations applied

## :material-help-circle: Flashcards

???+ question "What is the Chain of Responsibility pattern?"
    A behavioral pattern where a request is passed along a chain of handlers. Each handler decides to process the request or forward it to the next handler, decoupling the sender from the receiver.

???+ question "When should you use Chain of Responsibility?"
    Use it when more than one object may handle a request and the handler is not known a priori — such as event handling pipelines, logging frameworks with multiple severity levels, or middleware stacks where each layer may intercept a request.

???+ question "What are the key participants in Chain of Responsibility?"
    - **Handler**: Defines the interface for handling requests and optionally holds a reference to the next handler.
    - **ConcreteHandler**: Implements the handling logic; either handles the request or forwards it to the successor.
    - **Client**: Initiates the request to the first handler in the chain without knowing which handler will process it.

???+ question "How does Chain of Responsibility differ from Decorator?"
    Both chain objects together, but their intent differs. Decorator always calls through every wrapper to augment behavior, while Chain of Responsibility short-circuits — once a handler processes the request, the chain stops (unless explicitly forwarded). Decorator is about adding behavior; CoR is about selecting the responsible handler.

## :material-clipboard-check: Self Test

=== "Question 1"
    What problem does the Chain of Responsibility pattern solve?

=== "Answer 1"
    It solves the problem of coupling a request sender to a specific receiver. By chaining potential handlers together, the sender simply issues the request and each handler in the chain independently decides whether to handle it or pass it on. This allows handlers to be added, removed, or reordered without affecting the sender.

=== "Question 2"
    Name a real-world example of Chain of Responsibility in C++ standard library or embedded systems.

=== "Answer 2"
    In embedded systems, interrupt service routines (ISRs) often form a priority chain where a high-priority handler checks first, and lower-priority ones handle what remains. In C++ middleware, `std::set_terminate` and exception propagation stack-unwinding follow a chain model. In logging frameworks, handlers check log level thresholds before forwarding to the next handler.

## :material-check-circle: Summary

- Chain of Responsibility decouples request senders from receivers by threading a request through a sequence of potential handlers.
- Each handler independently decides whether to process the request or pass it to the next handler in the chain.
- The pattern requires care to ensure requests don't silently fall off the end of the chain — always add a default fallback handler.
- Chains should be kept short and focused; overly deep chains are a maintenance liability.
- **C++ tip:** In modern C++, a chain can be implemented as a `std::vector<std::function<bool(Request&)>>` — each function returns `true` if it handled the request, stopping the chain, or `false` to continue. This avoids virtual dispatch overhead while keeping handlers composable at runtime.
