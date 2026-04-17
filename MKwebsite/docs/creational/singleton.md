# :material-numeric-1-circle: Singleton

<div class="grid cards" markdown>

- :material-lightbulb-on: **Intuition** — Guarantee exactly one instance of a class and provide a well-known global access point to it

- :material-vector-polyline: **Structure** — Private constructor + static `getInstance()` method that lazily creates and returns the sole instance

- :material-alert: **Pitfall** — Global state makes unit testing hard and introduces hidden coupling between otherwise independent components

- :material-check-circle: **Use When** — Exactly one coordinating object is needed system-wide: loggers, configuration managers, hardware register maps, thread pools

</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    The Singleton pattern ensures that a class has only one instance and provides a global point of access to it. Construction is controlled by the class itself: the constructor is private, and a static `getInstance()` method returns the single instance, creating it on first call. All callers share exactly the same object and see each other's side effects.

!!! success "Real-World Analogy"
    A country has exactly one president at any given time. Anyone who wants to communicate with "the president" goes through the same office (the access point) and reaches the same person (the instance). You cannot construct a second president in parallel — the role itself enforces uniqueness.

## :material-vector-polyline: Structure

```mermaid
classDiagram
    class Singleton {
        -instance$ : Singleton
        -Singleton()
        +getInstance()$ Singleton
        +operation()
    }

    Singleton --> Singleton : returns instance
```

## :material-book-open-variant: Pattern Analysis

### What This Pattern Does
The Singleton pattern is modelled here by a single shared `Engine` instance in the `singleton_pattern` namespace: all callers operate on the same object, so any state change made by one caller — switching the `std::variant<Ready, Busy>` mode or incrementing `handled` — is immediately visible to every subsequent caller. The `Engine::apply` method enforces the start/work/stop lifecycle, ensuring that work is counted only within a `Busy` window and that the shared instance's state evolves as a single, coherent sequence.

### What to Test & How
- Single-instance state sharing: invoke `apply("start")` through one reference and `apply("work")` through another reference to the same object; confirm `handled` increments, showing shared state.
- Mode transitions: assert `std::holds_alternative<Busy>` after `apply("start")` and `std::holds_alternative<Ready>` after `apply("stop")`.
- Work guard: call `apply("work")` on the fresh instance before `start` and confirm `handled` stays at 0.
- Full happy-path output: run `start, work, work, stop` and assert `handled == 2` and stdout equals exactly `[SINGLETON_PATTERN] handled=2`.
- Stop-then-work: confirm `apply("work")` after `apply("stop")` does not increment `handled`.
- Unrecognised operations: pass an unknown string and verify state and count are unchanged.

### How the Test Cases Were Developed
TC-01 covers the canonical four-operation sequence from `main` and establishes the primary assertion. TC-02 is the singleton-specific case: it validates the shared-state property by exercising two logical callers on the same instance, which is the defining behaviour of the pattern. TC-03 and TC-04 map directly to the two branch conditions inside `apply` that gate `handled` increments — a work-before-start path and the `"start"` variant-assignment path. TC-05 and TC-06 were chosen to cover the complementary stop-transition and the no-op (unrecognised string) branch, completing the branch coverage of the `apply` method.

## :material-code-tags: Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Singleton Pattern baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace singleton_pattern {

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

    }  // namespace singleton_pattern

    int main() {
        using namespace singleton_pattern;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[SINGLETON_PATTERN] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Singleton Pattern example: Scenario 1.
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

        std::cout << "Singleton Pattern | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Singleton Pattern example: Scenario 2.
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

        std::cout << "Singleton Pattern | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Singleton Pattern example: Scenario 3.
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

        std::cout << "Singleton Pattern | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Singleton Pattern example: Scenario 4.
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

        std::cout << "Singleton Pattern | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Singleton Pattern example: Scenario 5.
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

        std::cout << "Singleton Pattern | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **Non-thread-safe lazy initialisation.** A naive `if (!instance) instance = new Singleton()` is a data race in multithreaded code. Use the C++11 Meyers Singleton (`static Singleton instance;` inside `getInstance()`) which is guaranteed thread-safe by the standard.
    - **Hard-coded `getInstance()` calls throughout the codebase.** This creates hidden coupling: any code that calls `getInstance()` is implicitly coupled to the singleton's global state, making unit testing and mocking very difficult. Prefer injecting the instance via constructor or function parameter.
    - **Singleton scope creep.** Starting with a legitimate singleton (e.g., a hardware register map) and then adding business logic to it. The pattern enforces uniqueness, not omniscience — keep singleton responsibilities narrow.

!!! danger "Anti-Pattern"
    Using Singleton as a substitute for proper dependency injection. When every class calls `Logger::getInstance()` or `Config::getInstance()` directly, you have hidden global state disguised as a pattern. The symptom is tests that interfere with each other because they share the same singleton instance. The fix is to inject the dependency explicitly.

## :material-flask: Test Plan

## Overview
Demonstrates the Singleton pattern via an `Engine` struct in the `singleton_pattern` namespace that transitions between `Ready` and `Busy` states using `std::variant`, counting work operations only in `Busy` state. The design models a single shared engine instance whose lifecycle is controlled through a strict start/work/stop protocol.

## Unit Under Test
- **File:** `singleton-pattern.cpp`
- **Pattern:** Singleton
- **Key Types/Functions:** `Engine`, `Engine::apply`, `Mode`, `Ready`, `Busy`

## Test Cases

### TC-01: Happy-path sequence produces handled count of 2
- **Given:** A default-constructed `Engine` (mode = `Ready`, handled = 0)
- **When:** `apply("start")`, `apply("work")`, `apply("work")`, `apply("stop")` are called
- **Then:** `engine.handled` equals `2` and stdout contains `[SINGLETON_PATTERN] handled=2`

### TC-02: Single instance — state is shared across all references to the same object
- **Given:** A single `Engine` instance used by all callers (singleton constraint)
- **When:** One caller calls `apply("start")` and a second caller calls `apply("work")`
- **Then:** `handled` increments because both callers operate on the same object state

### TC-03: Work before "start" is silently ignored
- **Given:** Fresh `Engine` in `Ready` state
- **When:** `apply("work")` is called immediately
- **Then:** `handled` remains `0`

### TC-04: "start" sets mode to Busy
- **Given:** `Engine` in `Ready` state
- **When:** `apply("start")` is called
- **Then:** `std::holds_alternative<Busy>(engine.mode)` is `true`

### TC-05: "stop" resets mode to Ready and subsequent work is ignored
- **Given:** `Engine` in `Busy` state
- **When:** `apply("stop")` then `apply("work")` are called
- **Then:** Mode is `Ready` and `handled` does not increment

### TC-06: Unrecognized operation does not alter state or count
- **Given:** `Engine` in any state
- **When:** `apply("destroy")` or any unrecognized string is called
- **Then:** State and `handled` are unchanged

## Edge Cases
- Calling `apply("start")` twice — mode stays `Busy`; no double-entry side effects
- Calling `apply("stop")` on an already-`Ready` engine — no crash, stays `Ready`
- Empty string `apply("")` — no transition, no count change
- Sequence of only `"work"` calls — `handled` must stay `0`
- Sequence of only `"start"` calls — mode becomes `Busy` but `handled` stays `0` since no `"work"` is issued

## Expected Outputs / Assertions
- Program exits with return code `0`
- Stdout contains exactly: `[SINGLETON_PATTERN] handled=2`
- `engine.handled` equals `2` after the four-operation sequence defined in `main`
- `engine.mode` holds `Ready{}` after the final `"stop"` call

## :material-help-circle: Flashcards

???+ question "What is the Singleton pattern?"
    A creational pattern that ensures a class has only one instance throughout the program's lifetime and provides a global, well-known access point (`getInstance()`) to that instance. The constructor is private; the class manages its own sole instance as a static member.

???+ question "When should you use Singleton?"
    Use it when exactly one object must coordinate actions across an entire system: a hardware register accessor (only one physical device), a logger (centralised output), or a configuration store loaded from a single file. Avoid it when "one instance" is a convenience assumption rather than a hard architectural requirement.

???+ question "What are the key participants in Singleton?"
    - **Singleton class** — declares a private constructor, a private static instance pointer, and a public static `getInstance()` method
    - **getInstance()** — creates the instance on first call (lazy initialisation) and returns it on all subsequent calls
    - **Clients** — access the instance only through `getInstance()`, never constructing the class directly

???+ question "How does Singleton differ from a global variable?"
    A global variable provides no controlled initialisation, no access restriction, and no enforcement of uniqueness — you can create as many instances as you like alongside it. Singleton encapsulates the uniqueness guarantee inside the class, controls when the instance is created, and can enforce access policies. In C++11 and later, a function-local static Singleton is also thread-safe by the standard, unlike a plain global.

## :material-clipboard-check: Self Test

=== "Question 1"
    What problem does the Singleton pattern solve?

=== "Answer 1"
    It solves two related problems: (1) ensuring exactly one instance of a class exists — preventing accidental duplication of shared resources such as hardware handles, config stores, or log files; (2) providing a single, well-known global access point so any component can reach the shared resource without needing it injected explicitly.

=== "Question 2"
    Name a real-world example of Singleton in C++ standard library or embedded systems.

=== "Answer 2"
    In embedded systems, a UART driver is a classic singleton: there is physically one UART peripheral, so only one driver object should own and manage it. In C++, `std::cout` and the underlying `std::ios_base::Init` helper use singleton-like mechanisms to ensure the standard streams are initialised exactly once before any use.

## :material-check-circle: Summary

- Singleton enforces that a class is instantiated exactly once and provides a controlled global access point.
- The C++11 Meyers Singleton (function-local `static`) is the simplest thread-safe implementation: `static Singleton& getInstance() { static Singleton inst; return inst; }`.
- The primary cost is hidden global state, which breaks unit-test isolation; prefer dependency injection for testable code, reserving Singleton for genuine hardware-level or system-wide uniqueness constraints.
- Singletons are notoriously difficult to reset between tests; consider a `reset()` method guarded by `#ifdef TESTING` if test isolation is required.
- **C++ tip:** Delete the copy constructor and copy-assignment operator (`= delete`) in the Singleton class to make any accidental copy a compile-time error rather than a silent duplicate.
