# :material-shield-lock: RAII Idiom

<div class="grid cards" markdown>
- :material-lightbulb-on: **Intuition** — Tie every resource's lifetime to an object's lifetime so the compiler guarantees cleanup even when exceptions occur
- :material-vector-polyline: **Structure** — Constructor acquires the resource; destructor releases it; the stack and scope do the rest
- :material-alert: **Pitfall** — Never acquire a resource before constructing the RAII wrapper; any code between acquisition and wrapping creates a leak window
- :material-check-circle: **Use When** — Managing any resource that must be paired with a cleanup — memory, file handles, mutexes, sockets, GPU buffers
</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    RAII exploits C++'s deterministic destruction guarantee: when an object goes out of scope (normally or via exception), its destructor runs unconditionally. By acquiring a resource in the constructor and releasing it in the destructor, the resource lifetime becomes exactly the object lifetime — and the language itself enforces cleanup with no explicit `try/finally` or `defer` needed.

!!! success "Real-World Analogy"
    A library book checkout system: when you borrow a book (constructor), you are on the hook to return it. The system automatically sends a return reminder when your membership expires (destructor). Even if you forget, the expiry guarantee ensures the book is reclaimed. The library never has to chase you down with manual cleanup code.

## :material-vector-polyline: Structure

```mermaid
flowchart TD
    A["Object constructed\n→ resource ACQUIRED"] --> B["Object lives on the stack\n(or as a member)"]
    B --> C{"Scope ends:\nnormal exit or exception?"}
    C -- normal --> D["Destructor called\n→ resource RELEASED"]
    C -- exception --> D
    D --> E["Resource returned\nto system — no leak"]
```

## :material-book-open-variant: Pattern Analysis

### What This Pattern Does
The RAII idiom ties resource acquisition to object construction and resource release to object destruction, ensuring resources are never leaked even in the presence of exceptions. In this file, `Engine::apply` demonstrates the acquire/release lifecycle: `"start"` acquires the `Busy{}` resource (transitions the `std::variant<Ready, Busy>` mode), `"stop"` releases it back to `Ready{}`, and `"work"` is only processed while the resource is held — mirroring the RAII invariant that guarded operations are only valid between acquisition and release.

### What to Test & How
- Verify `"start"` acquires `Busy{}` state: `std::holds_alternative<Busy>(engine.mode) == true` (in-process state inspection).
- Verify `"stop"` releases back to `Ready{}` state: `std::holds_alternative<Ready>(engine.mode) == true` (in-process state inspection).
- Verify `"work"` increments `engine.handled` only when the resource is held (`Busy` state) — the RAII guard condition.
- Capture stdout and assert the exact string `[RESOURCE_ACQUISITION_IS_INITIALIZATION_IDIOM] handled=2` after the canonical four-operation sequence.
- Test N-time `"work"` accumulation: applying `"work"` N times while `Busy` produces `handled == N` (linear accumulation check).
- Test that unknown commands leave both state and counter unchanged (negative-path test).

### How the Test Cases Were Developed
TC-01 maps to the canonical execution path in `main`. TC-02 and TC-06 directly test the RAII guard: `"work"` before acquisition (TC-02) and `"work"` in bulk (TC-06) verify that the `holds_alternative<Busy>` check acts as the RAII resource-held guard. TC-03 and TC-04 verify the acquire and release transitions independently. TC-05 tests the unknown-command fallthrough.

## :material-code-tags: Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Resource Acquisition Is Initialization Idiom baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace resource_acquisition_is_initialization_idiom {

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

    }  // namespace resource_acquisition_is_initialization_idiom

    int main() {
        using namespace resource_acquisition_is_initialization_idiom;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[RESOURCE_ACQUISITION_IS_INITIALIZATION_IDIOM] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Resource Acquisition Is Initialization Idiom example: Scenario 1.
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

        std::cout << "Resource Acquisition Is Initialization Idiom | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Resource Acquisition Is Initialization Idiom example: Scenario 2.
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

        std::cout << "Resource Acquisition Is Initialization Idiom | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Resource Acquisition Is Initialization Idiom example: Scenario 3.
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

        std::cout << "Resource Acquisition Is Initialization Idiom | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Resource Acquisition Is Initialization Idiom example: Scenario 4.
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

        std::cout << "Resource Acquisition Is Initialization Idiom | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Resource Acquisition Is Initialization Idiom example: Scenario 5.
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

        std::cout << "Resource Acquisition Is Initialization Idiom | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **Acquiring the resource outside the constructor** — any code between `open(fd)` and `MyWrapper(fd)` is a leak window if something throws; always acquire inside the constructor body.
    - **Throwing from destructors** — if a destructor throws while another exception is propagating, `std::terminate` is called; destructors must be `noexcept` (they are by default in C++11). Absorb or log errors rather than propagating them from destructors.
    - **Copying an RAII wrapper without correct semantics** — the default copy constructor shares the resource handle, leading to double-release; implement unique ownership (`= delete` copy, provide move) or reference-counted ownership (`shared_ptr` style) explicitly.

!!! danger "Anti-Pattern"
    Manual resource management with matching `acquire`/`release` pairs outside an RAII class: `lock(); doWork(); unlock();`. If `doWork()` throws or returns early, `unlock()` never runs. This is precisely the bug RAII exists to prevent — always wrap in a scope guard or a dedicated RAII type (`std::lock_guard`, `std::unique_lock`, etc.).

## :material-flask: Test Plan

## Overview
Demonstrates the RAII (Resource Acquisition Is Initialization) idiom using an `Engine` state machine that transitions between `Ready` and `Busy` modes via string commands, counting `"work"` operations that arrive while the engine is in the `Busy` state.

## Unit Under Test
- **File:** `resource-acquisition-is-initialization-idiom.cpp`
- **Pattern:** Resource Acquisition Is Initialization (RAII) Idiom
- **Key Types/Functions:** `Engine`, `Engine::apply`, `Ready`, `Busy`, `Mode`

## Test Cases

### TC-01: Canonical sequence yields handled=2
- **Given:** Default `Engine` (`mode=Ready{}`, `handled=0`)
- **When:** `{"start", "work", "work", "stop"}` applied
- **Then:** `engine.handled == 2`; stdout is `[RESOURCE_ACQUISITION_IS_INITIALIZATION_IDIOM] handled=2`

### TC-02: "work" while in Ready state is not counted
- **Given:** `Engine` with mode `Ready{}`
- **When:** `"work"` applied
- **Then:** `engine.handled == 0`

### TC-03: "start" acquires Busy state (analogous to resource acquisition)
- **Given:** Engine in `Ready`
- **When:** `"start"` applied
- **Then:** `std::holds_alternative<Busy>(engine.mode)` is `true`

### TC-04: "stop" releases Busy state (analogous to resource release)
- **Given:** Engine in `Busy`
- **When:** `"stop"` applied
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is `true`

### TC-05: Unrecognised operation leaves engine unchanged
- **Given:** Engine in `Busy` state, `handled=2`
- **When:** `"acquire"` (unknown) applied
- **Then:** State and counter unchanged

### TC-06: "work" counted per call — not in bulk
- **Given:** Engine in `Busy` state
- **When:** `"work"` applied `N` times
- **Then:** `engine.handled == N`

## Edge Cases
- `"start"` while already in `Busy`: re-acquires `Busy{}` with no additional effect
- `"stop"` while in `Ready`: re-assigns `Ready{}` with no effect on `handled`
- Empty string op: all branches bypassed; state unchanged
- Long alternating sequences: `handled` accumulates only during `Busy` windows

## Expected Outputs / Assertions
- stdout: `[RESOURCE_ACQUISITION_IS_INITIALIZATION_IDIOM] handled=2`
- `engine.handled == 2` after canonical four-op sequence
- `engine.handled == 0` for no `"work"` op
- Default `engine.mode` holds `Ready{}`
- After `"start"` mode holds `Busy{}`; after `"stop"` mode holds `Ready{}`

## :material-help-circle: Flashcards

???+ question "What is RAII?"
    Resource Acquisition Is Initialization — a C++ idiom where a resource (memory, mutex, file handle, etc.) is acquired in a class's constructor and released in its destructor. Because C++ guarantees that destructors run when objects leave scope (even via exceptions), RAII provides automatic, exception-safe resource management with no explicit cleanup code.

???+ question "When should you use RAII?"
    Always, for any resource that requires a paired cleanup action. Standard examples include heap memory (`unique_ptr`, `shared_ptr`), mutexes (`lock_guard`, `unique_lock`), file handles (`fstream`), and network sockets. Custom RAII wrappers should be written for any OS handle or hardware resource the standard library doesn't already wrap.

???+ question "What problem does RAII solve that simpler code cannot?"
    Manual resource management with explicit `acquire`/`release` pairs fails when control flow is complicated by exceptions, early returns, or multiple exit paths. RAII makes the destructor the single guaranteed cleanup point — no matter how control exits the scope, the resource is released.

???+ question "What are the C++ language features that make RAII work?"
    Deterministic destruction (destructors run at a known, predictable time — when the object leaves scope, not at a GC cycle), stack unwinding (destructors run even during exception propagation), and the fact that destructors are called in reverse construction order for all members and bases.

## :material-clipboard-check: Self Test

=== "Question 1"
    Why must RAII destructors be `noexcept`, and what should you do if the underlying release operation can fail?

=== "Answer 1"
    If a destructor throws while the stack is already unwinding from another exception, `std::terminate` is called immediately. Destructors are implicitly `noexcept` in C++11. If the release operation can fail (e.g., `fclose` returns an error), log or record the error inside the destructor but do not propagate the exception. Provide a separate explicit `close()` or `release()` method if callers need to handle release errors.

=== "Question 2"
    How does `std::lock_guard` implement RAII for mutexes, and what does its destructor guarantee?

=== "Answer 2"
    `std::lock_guard` acquires the mutex in its constructor (`mutex.lock()`) and releases it in its destructor (`mutex.unlock()`). Its copy constructor and assignment are deleted, preventing any sharing of the lock. When the `lock_guard` object leaves its enclosing scope — whether by normal return, exception, or break — the destructor runs unconditionally, ensuring the mutex is always unlocked with no possibility of deadlock from forgotten unlocks.

## :material-check-circle: Summary

- RAII ties resource lifetime to object lifetime using constructor/destructor pairs, eliminating the need for explicit cleanup code.
- The C++ stack-unwinding guarantee ensures destructors run even when exceptions are thrown.
- RAII wrappers should make their destructors `noexcept` and delete the copy constructor if the resource is non-shareable.
- The standard library provides RAII types for the most common resources: `unique_ptr`, `shared_ptr`, `lock_guard`, `fstream`, and more.
- **C++ standard:** RAII is a foundational C++ idiom predating any standard; smart pointers (`unique_ptr`, `shared_ptr`) are C++11; `scoped_lock` (multi-mutex) is C++17.
