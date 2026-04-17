# :material-weight: Flyweight

<div class="grid cards" markdown>
- :material-lightbulb-on: **Intuition** — Share the immutable part of an object's state across thousands of instances and pass the variable part in as context
- :material-vector-polyline: **Structure** — FlyweightFactory caches Flyweight objects keyed by intrinsic state; clients supply extrinsic state at call time
- :material-alert: **Pitfall** — The extrinsic state must be managed by the client; passing it incorrectly produces subtle bugs that look like shared-state corruption
- :material-check-circle: **Use When** — You have a large number of similar objects consuming excessive memory and most of their state is identical across instances
</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    The Flyweight pattern reduces memory usage by sharing as much data as possible between similar objects. It splits object state into intrinsic state (shared, immutable, stored in the flyweight) and extrinsic state (unique per context, passed in by the caller). A factory caches and reuses flyweight objects so that thousands of "instances" actually share a handful of unique objects.

!!! success "Real-World Analogy"
    Characters in a text editor: a document with a million characters does not create a million font objects. There are only a few unique fonts (the flyweights, with their intrinsic typeface, size, and style data). Each character position in the document stores only its coordinates and a reference to the shared font object — the coordinates are extrinsic state, the font is the flyweight.

## :material-vector-polyline: Structure

```mermaid
classDiagram
    class FlyweightFactory {
        -cache: map~key, Flyweight~
        +getFlyweight(intrinsicState) Flyweight
    }
    class Flyweight {
        -intrinsicState
        +operation(extrinsicState)
    }
    class ConcreteFlyweight {
        -intrinsicState
        +operation(extrinsicState)
    }
    class Client {
        -extrinsicState
        +doWork()
    }

    FlyweightFactory --> Flyweight : creates/caches
    Flyweight <|.. ConcreteFlyweight
    Client --> FlyweightFactory : requests flyweight
    Client --> Flyweight : calls with extrinsic state
```

## :material-book-open-variant: Pattern Analysis

### What This Pattern Does
The Flyweight pattern here separates intrinsic shared state (`Mode` variant — `Ready{}` or `Busy{}`) from extrinsic per-instance state (`handled` counter). The `Engine::apply` method operates on the shared intrinsic `Mode` variant, transitioning it between the two reusable states without duplicating the state definition. `handled` accumulates as extrinsic state that is contextually associated with the engine instance across `Busy` windows, demonstrating the Flyweight principle that the shared intrinsic object is reused while extrinsic context varies per call.

### What to Test & How
- Verify intrinsic state transitions: `apply("start")` sets `mode` to the shared `Busy{}` type; `apply("stop")` returns it to `Ready{}`.
- Verify extrinsic `handled` accumulates only during `Busy` intrinsic state — `"work"` in `Ready{}` leaves it unchanged.
- Verify the `Mode` variant is reused across multiple `start`/`stop` cycles (no new type instantiation creates unexpected behavior).
- Verify duplicate `"start"` calls do not multiply the extrinsic count per work unit — the shared intrinsic state must be idempotent to activate.
- Verify that unrecognized commands leave both intrinsic and extrinsic state unchanged.
- Verify multi-cycle extrinsic accumulation: two separate `Busy` windows correctly sum their work units.
- Testing approach: in-process `Engine` calls; `std::holds_alternative` for intrinsic state; `engine.handled` for extrinsic state; stdout capture for `[FLYWEIGHT_PATTERN] handled=2`.

### How the Test Cases Were Developed
TC-01 maps the canonical four-command sequence to verify baseline intrinsic/extrinsic separation. TC-02 specifically tests that the extrinsic `handled` counter is not incremented when the intrinsic state is `Ready{}` — the key Flyweight invariant that extrinsic work is gated by intrinsic state. TC-03 and TC-04 verify the two intrinsic state transitions. TC-05 confirms that unrecognized commands leave both state dimensions unchanged. TC-06 validates multi-cycle extrinsic accumulation, checking that the shared intrinsic variant type correctly reactivates for a second `Busy` window without corrupting the extrinsic total.

## :material-code-tags: Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Flyweight Pattern baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace flyweight_pattern {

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

    }  // namespace flyweight_pattern

    int main() {
        using namespace flyweight_pattern;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[FLYWEIGHT_PATTERN] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Flyweight Pattern example: Scenario 1.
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

        std::cout << "Flyweight Pattern | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Flyweight Pattern example: Scenario 2.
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

        std::cout << "Flyweight Pattern | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Flyweight Pattern example: Scenario 3.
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

        std::cout << "Flyweight Pattern | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Flyweight Pattern example: Scenario 4.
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

        std::cout << "Flyweight Pattern | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Flyweight Pattern example: Scenario 5.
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

        std::cout << "Flyweight Pattern | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **Accidentally mutating intrinsic state:** If a shared flyweight is modified by one client, all clients using it are affected. Intrinsic state must be truly immutable — enforce this with `const` or by making the flyweight members private with no setters.
    - **Misidentifying intrinsic vs extrinsic state:** If state varies per context it is extrinsic and must not be stored in the flyweight. Storing extrinsic state in the flyweight defeats the entire purpose and introduces shared-state bugs.
    - **Factory cache unbounded growth:** Without an eviction policy, the factory cache grows to hold every distinct intrinsic state ever requested, potentially consuming more memory than the problem it was meant to solve.

!!! danger "Anti-Pattern"
    Applying Flyweight to objects that are not numerous enough to justify the complexity. If you have a few hundred objects, the overhead of managing a factory and splitting state almost certainly costs more than it saves. Profile first — Flyweight is a targeted memory optimization, not a general design approach.

## :material-flask: Test Plan

## Overview
Demonstrates the Flyweight Pattern using an `Engine` struct with a shared `std::variant`-based `Mode` (`Ready`/`Busy`) that represents intrinsic shared state. The `handled` counter acts as extrinsic state accumulated while the engine is in the shared `Busy` mode.

## Unit Under Test
- **File:** `flyweight-pattern.cpp`
- **Pattern:** Flyweight
- **Key Types/Functions:** `Engine`, `Mode`, `Ready`, `Busy`, `Engine::apply`

## Test Cases

### TC-01: Normal operation — start, work twice, stop produces handled=2
- **Given:** A default-constructed `Engine` with `mode=Ready{}` and `handled=0`
- **When:** `apply("start")`, `apply("work")`, `apply("work")`, `apply("stop")` are called
- **Then:** `engine.handled` equals `2` and `engine.mode` holds `Ready{}`

### TC-02: Extrinsic work-count is not accumulated in Ready state
- **Given:** `Engine` with `mode=Ready{}` (intrinsic state is "not busy")
- **When:** `apply("work")` is called without first applying `"start"`
- **Then:** `engine.handled` stays `0`

### TC-03: Start sets the shared intrinsic state to Busy
- **Given:** `Engine` in `Ready{}` state
- **When:** `apply("start")` is called
- **Then:** `std::holds_alternative<Busy>(engine.mode)` is `true`

### TC-04: Stop restores intrinsic state to Ready
- **Given:** `Engine` in `Busy{}` state
- **When:** `apply("stop")` is called
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is `true`

### TC-05: Unrecognized command leaves both intrinsic and extrinsic state unchanged
- **Given:** `Engine` in any state
- **When:** `apply("flyweight")` or `apply("")` is called
- **Then:** `mode` and `handled` are unmodified

### TC-06: Extrinsic counter accumulates across multiple Busy cycles
- **Given:** A default-constructed `Engine`
- **When:** Sequence `"start","work","stop","start","work","work","stop"` is applied
- **Then:** `engine.handled` equals `3`

## Edge Cases
- The same `Mode` variant type is reused across calls, demonstrating shared intrinsic state reuse.
- Calling `apply("start")` multiple times in succession must not add extra increments per `"work"`.
- An empty `string_view` must not crash or alter the engine's state.
- Case-sensitive comparisons mean `"Work"` is ignored by the engine.

## Expected Outputs / Assertions
- Stdout line: `[FLYWEIGHT_PATTERN] handled=2`
- `engine.handled == 2` after canonical sequence `{"start","work","work","stop"}`
- `std::holds_alternative<Busy>(engine.mode) == true` after `"start"`
- `std::holds_alternative<Ready>(engine.mode) == true` after `"stop"`
- `engine.handled == 0` when only `"start"` and `"stop"` are applied

## :material-help-circle: Flashcards

???+ question "What is the Flyweight pattern?"
    Flyweight uses sharing to support a large number of fine-grained objects efficiently by separating each object's state into intrinsic state (shared across all instances with the same configuration, stored in the flyweight) and extrinsic state (unique per context, passed in by the caller at use time).

???+ question "When should you use Flyweight?"
    Use Flyweight when your application creates a very large number of objects that consume significant memory, most of the object state can be made extrinsic (passed in at call time rather than stored), and identical intrinsic-state objects can be safely shared. Classic scenarios include particle systems, text rendering, game entity instances, and tile-based maps.

???+ question "What are the key participants in Flyweight?"
    - **Flyweight:** Stores intrinsic (shared, immutable) state and defines the interface that accepts extrinsic state at operation time.
    - **ConcreteFlyweight:** A specific implementation of the flyweight.
    - **FlyweightFactory:** Creates and caches flyweight objects, returning an existing one when the same intrinsic state is requested again.
    - **Client:** Maintains or computes extrinsic state and passes it to flyweight operations.

???+ question "How does Flyweight differ from Singleton?"
    Singleton ensures only one instance of a class exists in the entire system. Flyweight ensures that objects with the same intrinsic state share one instance — there can be many distinct flyweights (one per unique intrinsic state), but only one per distinct configuration. The FlyweightFactory is more like a pool or cache than a Singleton.

## :material-clipboard-check: Self Test

=== "Question 1"
    What problem does the Flyweight pattern solve?

=== "Answer 1"
    Flyweight solves excessive memory consumption when a system uses a large number of objects that are mostly identical. By sharing the common (intrinsic) state and requiring callers to provide the variable (extrinsic) state, you can represent thousands of logical objects with a handful of actual shared objects in memory.

=== "Question 2"
    Name a real-world example of Flyweight in the C++ standard library or embedded systems.

=== "Answer 2"
    The string interning technique used in compilers and symbol tables is a Flyweight: each unique string literal is stored once in a pool and all references point to the same allocation. In embedded systems, a tile-based display where each tile type (grass, water, wall) is a shared flyweight object and each cell on the map stores only its coordinates plus a pointer to the shared tile type is a classic Flyweight — far more memory-efficient than copying tile data per cell.

## :material-check-circle: Summary

- Flyweight trades CPU complexity (managing external state) for memory savings at scale.
- The hard part is correctly identifying which state is intrinsic (sharable) and which is extrinsic (contextual) — getting this wrong produces subtle shared-state bugs.
- The FlyweightFactory is essential: without it, clients might create duplicate flyweights and lose all the memory savings.
- Flyweight objects must be immutable with respect to their intrinsic state; any mutation must go through a new flyweight creation.
- **C++ tip:** In C++, `std::string_view` and string interning with `std::unordered_map<std::string, const char*>` are efficient Flyweight-style patterns for read-only string data; for compile-time flyweights, `constexpr` tables of shared configuration structs achieve zero runtime overhead.
