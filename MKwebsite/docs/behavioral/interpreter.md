# :material-translate: Interpreter

<div class="grid cards" markdown>

- :material-lightbulb-on: **Intuition** — Define a grammar for a language and an interpreter that evaluates sentences in it.
- :material-vector-polyline: **Structure** — AbstractExpression with Terminal and NonTerminal subclasses evaluated in a shared Context.
- :material-alert: **Pitfall** — Grammar complexity grows quadratically with language features; switch to a parser generator early.
- :material-check-circle: **Use When** — You need to evaluate a simple, well-defined language such as expressions, queries, or config rules.

</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    The Interpreter pattern defines a grammar for a simple language and provides an interpreter object that can evaluate sentences in that language. Each rule in the grammar is represented by a class, and sentences are parsed into an abstract syntax tree (AST) of expression objects that are then evaluated recursively.

!!! success "Real-World Analogy"
    Think of a calculator that evaluates arithmetic expressions like `(3 + 4) * 2`. Each token — number, operator, parenthesis — is a terminal or non-terminal expression. The calculator builds a tree from these tokens (the grammar) and then walks it to compute the result (the interpretation). The same structure works for SQL WHERE clauses, regex engines, or configuration DSLs.

## :material-vector-polyline: Structure

```mermaid
classDiagram
    class Context {
        +variables: map
        +lookup(name) int
    }
    class AbstractExpression {
        <<interface>>
        +interpret(Context) int
    }
    class TerminalExpression {
        -value: int
        +interpret(Context) int
    }
    class NonTerminalExpression {
        -left: AbstractExpression
        -right: AbstractExpression
        +interpret(Context) int
    }

    AbstractExpression <|-- TerminalExpression
    AbstractExpression <|-- NonTerminalExpression
    NonTerminalExpression --> AbstractExpression : left, right
    TerminalExpression ..> Context
    NonTerminalExpression ..> Context
```

## :material-book-open-variant: Pattern Analysis

### What This Pattern Does
The Interpreter pattern is demonstrated by an `Engine` struct whose `apply` method interprets each string token against a small grammar: "start" is the terminal expression that switches `Engine::mode` from `Ready` to `Busy`; "work" is a non-terminal expression that fires only when the current mode is `Busy` and increments `Engine::handled`; and "stop" is the terminal expression that resets mode to `Ready`. The variant `std::variant<Ready, Busy>` holds the interpreter's current context, and the counter `handled` accumulates the semantic result of interpreting the token sequence.

### What to Test & How
- Verify the full token sequence `{start, work, work, stop}` is correctly interpreted as `handled == 2` with final mode `Ready` — in-process field inspection after sequential `apply` calls.
- Verify the initial interpreter context: a freshly constructed `Engine` has `holds_alternative<Ready>` true and `handled == 0`.
- Verify that the "work" terminal expression is context-sensitive: it is a no-op when interpreted in `Ready` context — inspect `handled` unchanged after `apply("work")` without prior "start".
- Verify each terminal expression in isolation: "start" produces `Busy` context; "stop" restores `Ready` context.
- Verify repeated "work" interpretation accumulates in `handled`: N interpretations in `Busy` context give `handled == N`.
- Verify unknown tokens are silently skipped by the interpreter — mode and `handled` unchanged.
- Capture stdout and assert the exact line printed by `main()`.

### How the Test Cases Were Developed
TC-01 replicates the sequence in `main()` as the primary regression, covering all three token types in correct order. TC-02 captures the zero-token baseline (no interpretation has occurred). TC-03 isolates the context-sensitive guard by feeding "work" with no preceding "start", mapping directly to the false branch of `holds_alternative<Busy>`. TC-04 and TC-05 verify each terminal expression individually so a single broken transition is detectable without the other masking it. TC-06 stress-tests the accumulation step by increasing N beyond 2 to confirm there is no early-exit logic. TC-07 confirms the interpreter's handling of tokens outside its defined grammar.

## :material-code-tags: Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Interpreter Pattern baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace interpreter_pattern {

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

    }  // namespace interpreter_pattern

    int main() {
        using namespace interpreter_pattern;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[INTERPRETER_PATTERN] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Interpreter Pattern example: Scenario 1.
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

        std::cout << "Interpreter Pattern | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Interpreter Pattern example: Scenario 2.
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

        std::cout << "Interpreter Pattern | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Interpreter Pattern example: Scenario 3.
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

        std::cout << "Interpreter Pattern | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Interpreter Pattern example: Scenario 4.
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

        std::cout << "Interpreter Pattern | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Interpreter Pattern example: Scenario 5.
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

        std::cout << "Interpreter Pattern | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **Grammar explosion**: Each new language feature requires new expression classes; the class count grows rapidly and becomes unmanageable for complex grammars. Switch to a proper parser (e.g., Boost.Spirit, PEGTL) when the grammar exceeds a handful of rules.
    - **No caching**: Interpreting the same sub-expression repeatedly without memoization wastes CPU, especially in recursive ASTs — combine with Flyweight or a results cache.
    - **Context threading**: Forgetting to thread the `Context` object through every `interpret()` call leads to global state or repeated lookups. Always pass context explicitly.

!!! danger "Anti-Pattern"
    Building an Interpreter for a language that already has a well-supported parser library is over-engineering. If the language is non-trivial (operator precedence, loops, functions), use an existing grammar framework instead of hand-rolling expression classes.

## :material-flask: Test Plan

## Overview
Demonstrates the Interpreter pattern using an `Engine` struct that interprets string-based operation tokens, transitioning between `Ready` and `Busy` states via a `std::variant` and counting the number of "work" tokens processed while in the `Busy` state.

## Unit Under Test
- **File:** `interpreter-pattern.cpp`
- **Pattern:** Interpreter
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

### TC-03: "work" token is not interpreted while in Ready state
- **Given:** An `Engine` in `Ready` state
- **When:** `apply("work")` is called
- **Then:** `engine.handled` stays 0 because the mode guard fails

### TC-04: "start" token is interpreted as a state transition to Busy
- **Given:** An `Engine` in `Ready` state
- **When:** `apply("start")` is called
- **Then:** `std::holds_alternative<Busy>(engine.mode)` is true

### TC-05: "stop" token is interpreted as a state transition back to Ready
- **Given:** An `Engine` in `Busy` state
- **When:** `apply("stop")` is called
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is true

### TC-06: Repeated "work" tokens while Busy accumulate handled count
- **Given:** An `Engine` after `apply("start")`
- **When:** `apply("work")` is called 3 times
- **Then:** `engine.handled == 3`

### TC-07: Unrecognised token is silently discarded
- **Given:** An `Engine` in `Busy` state with `handled == 1`
- **When:** `apply("noop")` is called
- **Then:** Mode remains `Busy` and `handled` remains 1

### TC-08: Printed output matches expected interpreter tag and count
- **Given:** The standard `main()` sequence executes
- **When:** The program runs to completion
- **Then:** stdout contains exactly `[INTERPRETER_PATTERN] handled=2`

## Edge Cases
- Issuing "start" when already Busy does not increment handled (start is not a work token)
- Issuing "stop" when already Ready is a no-op (no transition, no count change)
- An empty string `""` does not match any token and is silently discarded
- Sending "work" after "stop" does not increment handled because mode is Ready

## Expected Outputs / Assertions
- `engine.handled == 2` after the canonical four-operation sequence
- `std::holds_alternative<Ready>(engine.mode)` is true after final "stop"
- stdout line: `[INTERPRETER_PATTERN] handled=2\n`
- `engine.handled == 0` immediately after construction

## :material-help-circle: Flashcards

???+ question "What is the Interpreter pattern?"
    A behavioral pattern that defines a grammar for a language and provides an interpreter — a class hierarchy where each class represents one grammar rule — to evaluate sentences in that language. The AST is built from expression objects and evaluated by calling `interpret()` recursively.

???+ question "When should you use Interpreter?"
    Use it for simple, well-defined DSLs: boolean filter expressions, arithmetic evaluators, simple scripting languages, configuration query syntax, or rule engines. It is most appropriate when the grammar is stable and small (fewer than ~10 rules).

???+ question "What are the key participants in Interpreter?"
    - **AbstractExpression**: Interface with `interpret(Context&)`.
    - **TerminalExpression**: A leaf node in the AST — directly returns a value (e.g., a literal number or variable lookup).
    - **NonTerminalExpression**: A branch node that composes sub-expressions (e.g., addition, conjunction).
    - **Context**: Holds global information needed during interpretation (e.g., variable bindings).
    - **Client**: Builds the AST and invokes `interpret()` on the root.

???+ question "How does Interpreter differ from Strategy?"
    Strategy selects one algorithm from a family and executes it in full. Interpreter constructs an AST from grammar rules and recursively evaluates it — the "algorithm" is the grammar itself, and different input sentences follow different execution paths through the same tree structure.

## :material-clipboard-check: Self Test

=== "Question 1"
    What problem does the Interpreter pattern solve?

=== "Answer 1"
    Interpreter solves the problem of evaluating sentences in a language by mapping each grammar rule to a class. Instead of writing a large monolithic parser, you represent the grammar structurally as an object tree that can be composed and evaluated recursively. This makes it easy to extend the language by adding new expression classes without modifying existing ones.

=== "Question 2"
    Name a real-world example of Interpreter in C++ standard library or embedded systems.

=== "Answer 2"
    Regular expression engines (like `std::regex`) parse a pattern into an AST of expression objects (character classes, quantifiers, anchors) and interpret them against input strings. In embedded systems, a simple command parser that maps byte sequences to action objects follows the Interpreter structure — each opcode becomes a terminal expression and compound commands become non-terminal compositions.

## :material-check-circle: Summary

- Interpreter maps each grammar rule to a class, building an AST that is evaluated recursively via `interpret(Context&)`.
- It is ideal for small, stable grammars; larger grammars should use dedicated parser frameworks.
- Context objects should be passed explicitly to `interpret()` to avoid global state and enable re-entrant evaluation.
- The pattern composes naturally with Composite (for tree structure) and Flyweight (for sharing terminal expressions).
- **C++ tip:** `std::variant` with `std::visit` is a modern, allocation-free way to implement an expression AST in C++ — each variant alternative is an expression node, and `std::visit` dispatches the `interpret()` logic without virtual dispatch overhead.
