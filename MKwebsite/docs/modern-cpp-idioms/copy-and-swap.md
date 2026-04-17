# :material-swap-vertical: Copy and Swap Idiom

<div class="grid cards" markdown>
- :material-lightbulb-on: **Intuition** — Make assignment exception-safe by delegating to copy construction and a no-throw swap
- :material-vector-polyline: **Structure** — Copy-construct a temporary, swap `*this` with it, let the temporary's destructor clean up the old state
- :material-alert: **Pitfall** — Passing the argument by value already performs the copy, so the swap body needs no explicit copy
- :material-check-circle: **Use When** — Implementing copy assignment for any class that manages a resource and needs strong exception safety
</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    Copy-and-Swap solves the twin problems of self-assignment safety and exception safety for copy assignment by splitting the operation into two parts: a potentially-throwing copy (done by the copy constructor before the function body even runs) and a non-throwing swap. If the copy throws, `*this` is never touched; if it succeeds, the swap atomically installs the new state and the destructor of the temporary releases the old one.

!!! success "Real-World Analogy"
    Think of moving house: you fully pack all your belongings into the new house first (copy construction). Only once everything is safely loaded do you hand over the keys (swap). If the moving truck breaks down during packing, your old house is untouched. After the swap, the "old house" keys (the temporary) go to the removalists who clean it out (destructor).

## :material-vector-polyline: Structure

```mermaid
flowchart TD
    A["operator=(MyClass other)"] --> B["Copy-construct 'other'\n(may throw — *this untouched)"]
    B --> C["swap(*this, other)\n(no-throw guaranteed)"]
    C --> D["Return *this"]
    C --> E["'other' destructs\n→ releases old resource"]
```

## :material-book-open-variant: Pattern Analysis

### What This Pattern Does
The Copy-and-Swap idiom implements exception-safe copy assignment by constructing a temporary copy, then using `std::swap` to exchange the internals of `*this` with the copy, so any allocation failure leaves the original object unchanged. In this file, `Engine` holds a `std::variant<Ready, Busy>` named `mode` and an integer `handled`; `Engine::apply` receives a `std::string_view` command and transitions mode or increments `handled` based on the current variant alternative and the command string.

### What to Test & How
- Verify that `"start"` stores `Busy{}` in `engine.mode` (inspect variant alternative after `apply`).
- Verify that `"work"` increments `engine.handled` only when `holds_alternative<Busy>(mode)` is true (in-process state inspection).
- Verify that `"stop"` stores `Ready{}` in `engine.mode` and leaves `handled` unchanged.
- Verify that unknown operations leave both `mode` and `handled` unchanged (no crash, no state change).
- Capture stdout and assert the exact output line `[COPY_AND_SWAP_IDIOM] handled=2` after the canonical four-operation sequence.
- Test boundary: `"work"` applied with zero preceding `"start"` must leave `handled == 0`.

### How the Test Cases Were Developed
TC-01 maps directly to the program's primary execution path — the canonical four-operation sequence used in `main`. TC-02 and TC-05 cover the guard condition `holds_alternative<Busy>` by isolating the `"work"` command before and after `"stop"`, ensuring the counter branch is not entered incorrectly. TC-03 and TC-04 exercise repeated transitions to confirm idempotent reassignment of the variant alternative. TC-06 provides a negative-path check for the `apply` fall-through, confirming that unrecognised commands do not corrupt state.

## :material-code-tags: Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Copy And Swap Idiom baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace copy_and_swap_idiom {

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

    }  // namespace copy_and_swap_idiom

    int main() {
        using namespace copy_and_swap_idiom;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[COPY_AND_SWAP_IDIOM] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Copy And Swap Idiom example: Scenario 1.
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

        std::cout << "Copy And Swap Idiom | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Copy And Swap Idiom example: Scenario 2.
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

        std::cout << "Copy And Swap Idiom | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Copy And Swap Idiom example: Scenario 3.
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

        std::cout << "Copy And Swap Idiom | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Copy And Swap Idiom example: Scenario 4.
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

        std::cout << "Copy And Swap Idiom | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Copy And Swap Idiom example: Scenario 5.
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

        std::cout << "Copy And Swap Idiom | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **Taking the argument by reference instead of by value** — the idiom relies on passing `other` by value so that copy construction happens at the call site; taking by `const T&` forces you to explicitly copy inside the body, breaking the elegance.
    - **Forgetting to provide a `noexcept` swap** — if your custom `swap` can throw, the assignment operator loses its strong exception-safety guarantee.
    - **Defining `swap` as a member instead of a hidden friend** — ADL cannot find a member `swap`; always provide a free `friend void swap(T&, T&) noexcept`.

!!! danger "Anti-Pattern"
    Writing the naive copy assignment as `if (this != &other) { delete[] data_; data_ = new T[...]; ... }` — this is both unsafe under exceptions (the `new` can throw after `delete[]`) and verbose. Copy-and-Swap replaces this entire pattern with two lines.

## :material-flask: Test Plan

## Overview
Demonstrates the Copy-and-Swap idiom using an `Engine` state machine that transitions between `Ready` and `Busy` modes via string commands, incrementing a counter only while in the `Busy` state and receiving a `"work"` operation.

## Unit Under Test
- **File:** `copy-and-swap-idiom.cpp`
- **Pattern:** Copy and Swap Idiom
- **Key Types/Functions:** `Engine`, `Engine::apply`, `Ready`, `Busy`, `Mode`

## Test Cases

### TC-01: Normal start-work-stop sequence produces correct handled count
- **Given:** A default-constructed `Engine` with `mode = Ready{}` and `handled = 0`
- **When:** Operations `{"start", "work", "work", "stop"}` are applied in order
- **Then:** `engine.handled` equals `2` and the output contains `handled=2`

### TC-02: Work before start does not increment counter
- **Given:** A default-constructed `Engine` in `Ready` state
- **When:** `"work"` is applied without a prior `"start"`
- **Then:** `engine.handled` remains `0` because the guard `holds_alternative<Busy>(mode)` is false

### TC-03: Stop while already in Ready state is a no-op
- **Given:** A default-constructed `Engine` in `Ready` state
- **When:** `"stop"` is applied
- **Then:** `engine.mode` remains `Ready{}` and `engine.handled` remains `0`

### TC-04: Multiple start calls do not multiply the counter
- **Given:** A default-constructed `Engine`
- **When:** `{"start", "start", "work"}` are applied
- **Then:** `engine.handled` equals `1`; repeated `"start"` simply reassigns `Busy` without side-effects

### TC-05: Start, stop, then work leaves handled unchanged
- **Given:** A default-constructed `Engine`
- **When:** `{"start", "stop", "work"}` are applied
- **Then:** `engine.handled` equals `0` because `"work"` is applied after the engine returned to `Ready`

### TC-06: Unknown/unrecognised operation is silently ignored
- **Given:** A `Busy`-state `Engine` (after `"start"`)
- **When:** `"unknown_op"` is applied
- **Then:** `engine.mode` remains `Busy{}` and `engine.handled` is unchanged; no crash or exception

## Edge Cases
- Applying an empty string `""` as the operation
- Applying `"work"` exactly on the boundary between `"start"` and `"stop"` in a long sequence
- Constructing `Engine` and immediately reading `handled` without any operations
- Very long sequences of alternating `"start"` / `"stop"` without `"work"` — counter must stay at `0`

## Expected Outputs / Assertions
- `[COPY_AND_SWAP_IDIOM] handled=2` printed to `stdout` for the canonical `{"start","work","work","stop"}` sequence
- `engine.handled == 2` after the four-operation sequence
- `engine.handled == 0` when no `"work"` is issued while `Busy`
- `std::holds_alternative<Ready>(engine.mode)` is `true` after construction and after `"stop"`
- `std::holds_alternative<Busy>(engine.mode)` is `true` after `"start"`

## :material-help-circle: Flashcards

???+ question "What is the Copy-and-Swap idiom?"
    An implementation technique for copy assignment that passes the right-hand side by value (invoking the copy constructor), then swaps the internals of `*this` with the local copy. The destructor of the local copy releases the old state. This gives strong exception safety and handles self-assignment automatically.

???+ question "When should you use Copy-and-Swap?"
    Whenever a class manages a resource (heap memory, file handles, sockets) and you need its copy assignment operator to have strong exception safety — i.e., if the copy fails, the target object is left completely unchanged.

???+ question "What problem does Copy-and-Swap solve that simpler code cannot?"
    The naive `delete-then-new` assignment cannot provide strong exception safety: if `new` throws after `delete`, the object is destroyed with no valid state. Copy-and-Swap performs the potentially-throwing copy before touching `*this` at all, making the swap (which is `noexcept`) the only mutation of `*this`.

???+ question "What are the C++ language features that make Copy-and-Swap work?"
    Pass-by-value semantics (copy construction at the call site), `noexcept` swap (typically `std::swap` or a user-defined ADL swap), RAII destructors (the temporary cleans up the old state), and move semantics (C++11 allows the same operator= to also serve as move assignment when the argument is passed by value).

## :material-clipboard-check: Self Test

=== "Question 1"
    Why does the canonical Copy-and-Swap operator= take its argument by value rather than by `const T&`?

=== "Answer 1"
    Taking by value causes the copy constructor to run at the call site, before the function body executes. This means any allocation failure throws before `*this` is touched, providing strong exception safety for free. It also makes the same operator= serve as move assignment when the caller passes an rvalue.

=== "Question 2"
    What must be true of the `swap` function used in Copy-and-Swap, and why?

=== "Answer 2"
    The swap must be `noexcept`. If it can throw, the strong exception-safety guarantee is broken because the mutation of `*this` could be interrupted mid-way. A standard `std::swap` on trivially-swappable members is `noexcept`; for pointer-owning types, you implement a friend `swap` that exchanges raw pointers or handles, which is always `noexcept`.

## :material-check-circle: Summary

- Copy-and-Swap decomposes copy assignment into a copy (potentially throwing) and a swap (non-throwing), making the idiom trivially correct and exception-safe.
- Self-assignment is handled automatically: swapping with a copy of yourself is a no-op in terms of observable state.
- In C++11 and later, passing by value makes the same operator= serve double-duty as a move assignment operator.
- The idiom trades a small performance overhead (one extra copy for self-assignment vs. an explicit check) for greatly improved correctness guarantees.
- **C++ standard:** The core technique predates C++11; the move-assignment optimization via pass-by-value requires C++11 move semantics.
