# :material-format-list-bulleted: Iterator

<div class="grid cards" markdown>

- :material-lightbulb-on: **Intuition** — Traverse a collection element by element without knowing its internal structure.
- :material-vector-polyline: **Structure** — Aggregate creates a ConcreteIterator that walks its elements via a common Iterator interface.
- :material-alert: **Pitfall** — Modifying a collection while iterating over it invalidates the iterator and causes undefined behavior.
- :material-check-circle: **Use When** — You need uniform traversal across different collection types, or multiple simultaneous traversals.

</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    The Iterator pattern provides a standard way to sequentially access elements of an aggregate object without exposing its underlying representation (array, linked list, tree, etc.). By separating the traversal logic from the collection, multiple iterators can traverse the same collection simultaneously, and clients can work with any collection type through a uniform interface.

!!! success "Real-World Analogy"
    A TV remote's channel-up button is an iterator — you don't need to know whether channels are stored in an array, a sorted list, or a sparse set. You just call `next()` and the remote abstracts away the storage. You can also hand the remote to someone else and they'll start their own traversal independently.

## :material-vector-polyline: Structure

```mermaid
classDiagram
    class Aggregate {
        <<interface>>
        +createIterator() Iterator
    }
    class ConcreteAggregate {
        -items: vector
        +createIterator() Iterator
    }
    class Iterator {
        <<interface>>
        +first() void
        +next() void
        +isDone() bool
        +currentItem() Item
    }
    class ConcreteIterator {
        -aggregate: ConcreteAggregate
        -current: int
        +first() void
        +next() void
        +isDone() bool
        +currentItem() Item
    }

    Aggregate <|-- ConcreteAggregate
    Iterator <|-- ConcreteIterator
    ConcreteAggregate --> ConcreteIterator : creates
    ConcreteIterator --> ConcreteAggregate : references
```

## :material-book-open-variant: Pattern Analysis

### What This Pattern Does
The Iterator pattern is demonstrated by an `Engine` struct that uses an internal `std::array` of operation strings and iterates over them sequentially via `Engine::apply`, advancing through the collection element by element. The `std::variant<Ready, Busy>` mode serves as the context that changes as the iterator traverses the sequence, and `Engine::handled` accumulates a count of elements that satisfy the "work" predicate encountered during iteration while in `Busy` mode.

### What to Test & How
- Verify that iterating the complete sequence `{start, work, work, stop}` yields `handled == 2` and final mode `Ready` — inspect fields after all `apply` calls.
- Verify the pre-iteration state: `Engine` with nothing applied has `holds_alternative<Ready>` true and `handled == 0`.
- Verify the per-element guard: iterating a "work" element while in `Ready` mode (before "start") does not increment `handled`.
- Verify each individual element produces the expected mode transition when applied in isolation.
- Verify accumulation: iterating N "work" elements while in `Busy` mode gives `handled == N`.
- Verify iteration over unknown elements produces no side effect — mode and `handled` unchanged.
- Capture stdout and assert the expected line from `main()`.

### How the Test Cases Were Developed
TC-01 uses the standard four-element traversal from `main()` as the primary end-to-end case. TC-02 establishes the zero-iteration baseline, confirming the iterator's start state. TC-03 maps the guard condition `holds_alternative<Busy>` to the case where the "work" element is encountered before any mode-switching element has been iterated. TC-04 and TC-05 verify the two mode-transition elements individually so that failures in either transition path are immediately identifiable without the full sequence hiding them. TC-06 goes beyond the canonical two-work-element test to confirm unbounded accumulation. TC-07 uses an element not recognised by any branch to confirm the iterator handles exhaustive but unmatched traversal silently.

## :material-code-tags: Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Iterator Pattern baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace iterator_pattern {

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

    }  // namespace iterator_pattern

    int main() {
        using namespace iterator_pattern;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[ITERATOR_PATTERN] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Iterator Pattern example: Scenario 1.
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

        std::cout << "Iterator Pattern | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Iterator Pattern example: Scenario 2.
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

        std::cout << "Iterator Pattern | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Iterator Pattern example: Scenario 3.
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

        std::cout << "Iterator Pattern | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Iterator Pattern example: Scenario 4.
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

        std::cout << "Iterator Pattern | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Iterator Pattern example: Scenario 5.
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

        std::cout << "Iterator Pattern | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **Iterator invalidation**: Adding or removing elements from a `std::vector` while iterating it invalidates all iterators, causing undefined behavior. Use index-based loops or copy the container before modifying it.
    - **Forgetting `const` iterators**: Passing a non-const iterator when only read access is needed prevents use with `const` collections and violates the principle of least privilege.
    - **Confusing iterator categories**: Using a forward iterator where a random-access iterator is required (e.g., `std::sort`) causes compile errors or performance degradation.

!!! danger "Anti-Pattern"
    Exposing the collection's internal index or pointer directly on the aggregate class (e.g., `getArray()`, `getSize()`) breaks encapsulation and turns clients into implicit iterators with no protection against out-of-bounds access. Always provide a proper iterator interface.

## :material-flask: Test Plan

## Overview
Demonstrates the Iterator pattern using an `Engine` struct that iterates over a sequence of string operations stored in a `std::array`, transitioning between `Ready` and `Busy` states and counting the number of "work" operations processed while in the `Busy` state.

## Unit Under Test
- **File:** `iterator-pattern.cpp`
- **Pattern:** Iterator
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

### TC-03: Iterating only "work" operations without "start" yields handled=0
- **Given:** An `Engine` in `Ready` state
- **When:** A sequence of only "work" operations is iterated and applied
- **Then:** `engine.handled` remains 0

### TC-04: "start" causes mode to become Busy during iteration
- **Given:** An `Engine` in `Ready` state
- **When:** `apply("start")` is called as part of iterating the ops array
- **Then:** `std::holds_alternative<Busy>(engine.mode)` is true

### TC-05: "stop" causes mode to become Ready during iteration
- **Given:** An `Engine` in `Busy` state during an iteration pass
- **When:** `apply("stop")` is encountered during iteration
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is true

### TC-06: Iterating only "start" then multiple "work" ops counts all work items
- **Given:** An `Engine` and a sequence `{"start", "work", "work", "work"}`
- **When:** The sequence is iterated and each op applied
- **Then:** `engine.handled == 3`

### TC-07: Unknown operation encountered during iteration is skipped silently
- **Given:** An `Engine` in `Busy` state iterating a sequence
- **When:** An unknown token like "idle" is encountered
- **Then:** Mode and handled count are unchanged

### TC-08: Printed output matches expected tag and count
- **Given:** The standard `main()` sequence executes
- **When:** The program runs to completion
- **Then:** stdout contains exactly `[ITERATOR_PATTERN] handled=2`

## Edge Cases
- An empty ops array produces `handled == 0` and mode remains Ready
- An array containing only "start" produces `handled == 0` (no work ops follow)
- Repeated start/stop cycles within a single iteration correctly gate work counting
- The range-based for loop iterates all elements in the array order

## Expected Outputs / Assertions
- `engine.handled == 2` after the canonical four-operation sequence
- `std::holds_alternative<Ready>(engine.mode)` is true after final "stop"
- stdout line: `[ITERATOR_PATTERN] handled=2\n`
- `engine.handled == 0` immediately after construction

## :material-help-circle: Flashcards

???+ question "What is the Iterator pattern?"
    A behavioral pattern that provides a way to sequentially access elements of an aggregate object without exposing its underlying representation. It separates the traversal logic from the collection, allowing clients to iterate uniformly over different collection types.

???+ question "When should you use Iterator?"
    Use Iterator when you need a uniform interface to traverse different collection types, when you want to support multiple simultaneous traversals of the same collection, or when you want to decouple traversal algorithms from the collections they operate on.

???+ question "What are the key participants in Iterator?"
    - **Iterator**: Interface defining `first()`, `next()`, `isDone()`, and `currentItem()`.
    - **ConcreteIterator**: Implements the traversal for a specific aggregate, tracking current position.
    - **Aggregate**: Interface defining `createIterator()`.
    - **ConcreteAggregate**: Creates and returns a ConcreteIterator for its elements.

???+ question "How does Iterator differ from Visitor?"
    Iterator traverses a collection to access each element in turn, leaving what you do with each element open. Visitor traverses a collection and applies a specific operation to each element type — the "what to do" is baked into the visitor. Iterator is about traversal; Visitor is about applying operations across a structure.

## :material-clipboard-check: Self Test

=== "Question 1"
    What problem does the Iterator pattern solve?

=== "Answer 1"
    Iterator solves the problem of traversing collections in a way that is independent of the collection's internal structure. Without it, clients must know whether to index an array, dereference a pointer, or call a `next()` method — different collections require different access patterns. Iterator encapsulates this logic behind a uniform interface so that the same traversal code works with any collection.

=== "Question 2"
    Name a real-world example of Iterator in C++ standard library or embedded systems.

=== "Answer 2"
    The entire C++ Standard Library is built around iterators. `std::vector::iterator`, `std::list::iterator`, and `std::map::iterator` all implement the Iterator pattern, enabling generic algorithms like `std::find`, `std::transform`, and `std::sort` to work with any container. In embedded systems, ring-buffer iterators allow sequential access to circular log buffers without exposing the read/write head indices.

## :material-check-circle: Summary

- Iterator decouples the traversal of a collection from its storage representation.
- C++ implements this natively via iterator concepts (InputIterator, ForwardIterator, RandomAccessIterator) and range-based for loops.
- Always prefer range-based for loops or STL algorithms over manual index arithmetic — they use iterators internally and are less error-prone.
- Never modify a container's size while iterating with its iterators unless using iterator-returning mutation methods like `erase()` which return the next valid iterator.
- **C++ tip:** C++20 ranges (`std::views::filter`, `std::views::transform`) compose iterators lazily with zero allocations, replacing manual iterator loops with declarative pipelines that are both more readable and more efficient.
