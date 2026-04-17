# :material-eye: Observer

<div class="grid cards" markdown>

- :material-lightbulb-on: **Intuition** — When a subject changes state, all registered observers are notified automatically.
- :material-vector-polyline: **Structure** — Subject maintains a list of Observers and calls `update()` on each when state changes.
- :material-alert: **Pitfall** — Observers that hold a raw pointer to the subject may dangle if the subject is destroyed first.
- :material-check-circle: **Use When** — A change in one object must trigger updates in others, and you don't know how many at compile time.

</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    The Observer pattern defines a one-to-many dependency between objects so that when one object (the Subject) changes state, all its dependents (Observers) are notified and updated automatically. This lets the Subject and its Observers evolve independently — new observers can be added without modifying the subject.

!!! success "Real-World Analogy"
    A newsletter subscription service: the newsletter publisher (Subject) maintains a list of subscribers (Observers). When a new edition is published, the publisher sends it to all subscribers. Subscribers can join or leave the list at any time without the publisher needing to know who they are or how many there are.

## :material-vector-polyline: Structure

```mermaid
classDiagram
    class Subject {
        -observers: list~Observer~
        -state: State
        +attach(Observer) void
        +detach(Observer) void
        +notify() void
        +getState() State
    }
    class Observer {
        <<interface>>
        +update(Subject) void
    }
    class ConcreteObserver {
        -observedState: State
        +update(Subject) void
    }

    Subject --> Observer : notifies
    Observer <|-- ConcreteObserver
    ConcreteObserver ..> Subject : reads state
```

## :material-book-open-variant: Pattern Analysis

### What This Pattern Does
The Observer pattern is demonstrated by an `Engine` struct that acts as the observable subject: its internal `std::variant<Ready, Busy>` mode is the observed state, and `Engine::apply` is the method that triggers state-change notifications. When "start" is applied the subject's state changes to `Busy` (all observers would be notified); when "work" is applied while `Busy`, `handled` is incremented as the observable event count; and "stop" transitions back to `Ready`. The `handled` field represents the cumulative event count that observers would receive and accumulate.

### What to Test & How
- Verify the full notification cycle `{start, work, work, stop}` produces `handled == 2` and final mode `Ready` — in-process field inspection.
- Verify the subject's initial observable state: `Engine` constructed has `holds_alternative<Ready>` true and `handled == 0`.
- Verify the guard: a "work" event while in `Ready` mode produces no observable notification — `handled` stays 0.
- Verify each state-change event individually: "start" transitions mode to `Busy`; "stop" transitions it back to `Ready`.
- Verify cumulative event counting: N "work" events in `Busy` mode give `handled == N`.
- Verify unknown events do not change the observable state or event count.
- Capture stdout and assert the expected output line from `main()`.

### How the Test Cases Were Developed
TC-01 covers the complete observable event sequence from `main()`, confirming that two state-change notifications (start and stop) and two work events produce the correct accumulated count. TC-02 validates the zero-notification baseline — the subject's state before any events are published. TC-03 is derived from the `holds_alternative<Busy>` guard: firing a "work" event before any "start" event exercises the branch where the subject is not in the state that observers care about. TC-04 and TC-05 test each state-transition notification atomically. TC-06 confirms there is no cap on the number of observable work events by sending N=5. TC-07 sends a non-matching event to confirm the subject does not emit spurious notifications.

## :material-code-tags: Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Observer Pattern baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace observer_pattern {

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

    }  // namespace observer_pattern

    int main() {
        using namespace observer_pattern;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[OBSERVER_PATTERN] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Observer Pattern example: Scenario 1.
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

        std::cout << "Observer Pattern | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Observer Pattern example: Scenario 2.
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

        std::cout << "Observer Pattern | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Observer Pattern example: Scenario 3.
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

        std::cout << "Observer Pattern | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Observer Pattern example: Scenario 4.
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

        std::cout << "Observer Pattern | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Observer Pattern example: Scenario 5.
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

        std::cout << "Observer Pattern | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **Dangling observer pointers**: If observers are destroyed before the subject and you store raw pointers, the subject will call `update()` on a dead object. Use `std::weak_ptr<Observer>` in the subject's list and check validity before calling.
    - **Notification storms**: If an observer's `update()` modifies the subject's state, it triggers another round of notifications, potentially causing infinite recursion. Guard against re-entrant notifications with a flag.
    - **Forgetting to deregister**: Observers that don't unsubscribe before destruction leave dangling entries in the subject, causing crashes on the next notification.

!!! danger "Anti-Pattern"
    Notifying observers synchronously inside a mutex-protected state change causes deadlocks if the observer tries to read the subject's state (which is also mutex-protected). Always release the lock before calling observer `update()` methods, or use an async notification queue.

## :material-flask: Test Plan

## Overview
Demonstrates the Observer pattern using an `Engine` struct that maintains a `std::variant<Ready, Busy>` mode and notifies observers (conceptually) of state changes caused by string operation commands, counting the number of "work" events processed while the engine is in the `Busy` state.

## Unit Under Test
- **File:** `observer-pattern.cpp`
- **Pattern:** Observer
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

### TC-03: Observer does not record work events in Ready state
- **Given:** An `Engine` in `Ready` state
- **When:** `apply("work")` is called (subject fires event, but mode gate prevents counting)
- **Then:** `engine.handled` remains 0

### TC-04: "start" event transitions the observed subject to Busy
- **Given:** An `Engine` in `Ready` state
- **When:** `apply("start")` is called
- **Then:** `std::holds_alternative<Busy>(engine.mode)` is true

### TC-05: "stop" event transitions the observed subject back to Ready
- **Given:** An `Engine` in `Busy` state
- **When:** `apply("stop")` is called
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is true

### TC-06: Multiple consecutive "work" events while Busy are all counted
- **Given:** An `Engine` after `apply("start")`
- **When:** `apply("work")` is called 6 times
- **Then:** `engine.handled == 6`

### TC-07: Unknown event type is silently discarded
- **Given:** An `Engine` in `Busy` state with `handled == 1`
- **When:** `apply("tick")` is called
- **Then:** Mode remains `Busy` and `handled` remains 1

### TC-08: Printed output matches expected observer tag and count
- **Given:** The standard `main()` sequence executes
- **When:** The program runs to completion
- **Then:** stdout contains exactly `[OBSERVER_PATTERN] handled=2`

## Edge Cases
- Applying "stop" when already in Ready state is a no-op (no second transition)
- Applying "start" when already in Busy state does not increment handled
- Empty operation string does not match any branch; state is unchanged
- Interleaving start/stop/work in non-canonical order changes the final handled count

## Expected Outputs / Assertions
- `engine.handled == 2` after the canonical four-operation sequence
- `std::holds_alternative<Ready>(engine.mode)` is true after final "stop"
- stdout line: `[OBSERVER_PATTERN] handled=2\n`
- `engine.handled == 0` immediately after construction

## :material-help-circle: Flashcards

???+ question "What is the Observer pattern?"
    A behavioral pattern that defines a one-to-many dependency: when a Subject changes state, all registered Observers are notified and updated automatically. It enables open-ended extensibility — new observers can be added without modifying the subject.

???+ question "When should you use Observer?"
    Use Observer when a change in one object requires changing others and you don't know how many objects need to change, or when objects should be able to notify others without making assumptions about who those objects are — event systems, GUI data binding, model-view synchronization, reactive streams.

???+ question "What are the key participants in Observer?"
    - **Subject**: Maintains a list of observers; notifies them via `notify()` when state changes; provides `attach()` and `detach()`.
    - **Observer**: Interface with `update(Subject&)` called by the subject on state change.
    - **ConcreteObserver**: Implements `update()` to synchronize its state with the subject's state.

???+ question "How does Observer differ from Mediator?"
    Observer sets up a one-to-many, one-directional notification from subject to passive observers. Mediator sets up many-to-many, bidirectional coordination between active colleagues that all interact. In Observer, the subject doesn't know observers' types; in Mediator, the mediator knows and actively coordinates all colleagues.

## :material-clipboard-check: Self Test

=== "Question 1"
    What problem does the Observer pattern solve?

=== "Answer 1"
    Observer solves the problem of keeping multiple objects synchronized with one another's state without tightly coupling them. Without it, a subject would need to explicitly call every interested object after each state change — requiring it to know who those objects are and coupling subject to all its dependents. Observer inverts this: dependents register themselves with the subject and the subject broadcasts changes blindly, achieving loose coupling and open extensibility.

=== "Question 2"
    Name a real-world example of Observer in C++ standard library or embedded systems.

=== "Answer 2"
    C++ signals and slots (Qt's `QObject::connect`, Boost.Signals2) implement Observer. In embedded systems, GPIO interrupt callbacks register observers on a pin state-change subject — when the pin transitions, all registered callbacks (observers) are invoked. The C++20 `std::stop_token`/`std::stop_callback` mechanism is also an Observer variant where callbacks register to be notified when a stop is requested.

## :material-check-circle: Summary

- Observer creates a publish-subscribe relationship: subjects broadcast state changes; observers react independently.
- Always use `std::weak_ptr` for observer references in the subject's list to avoid dangling pointer crashes.
- Never call observer `update()` while holding a mutex that the observer might need — release the lock first.
- Consider an asynchronous notification queue (producer-consumer) when observers are slow or can block.
- **C++ tip:** `std::function<void(const Event&)>` stored in a `std::vector` is a lightweight, allocation-friendly observer list that avoids virtual dispatch. Erase-remove idiom keeps the list clean when observers unsubscribe. For thread safety, protect the list with `std::shared_mutex` and use `std::weak_ptr` callbacks.
