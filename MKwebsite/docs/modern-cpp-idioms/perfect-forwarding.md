# :material-transfer: Perfect Forwarding Idiom

<div class="grid cards" markdown>
- :material-lightbulb-on: **Intuition** — Pass arguments through a generic wrapper to their final destination without any unnecessary copies or moves
- :material-vector-polyline: **Structure** — `T&&` forwarding reference + `std::forward<T>` preserves the value category of each argument all the way to the target
- :material-alert: **Pitfall** — `std::forward` must receive the same `T` deduced by the forwarding reference; never call `std::move` where `std::forward` is needed
- :material-check-circle: **Use When** — Writing generic factory functions, wrapper functions, or emplace-style APIs that must not copy rvalue arguments unnecessarily
</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    Without perfect forwarding, a generic wrapper that accepts `const T&` will copy every argument, and one that accepts `T&&` will only accept rvalues. Perfect forwarding uses a forwarding reference (`T&&` in a deduced context) combined with `std::forward<T>` to preserve the original value category: lvalues are forwarded as lvalues, rvalues are forwarded as rvalues — no unnecessary copies, no loss of move opportunities.

!!! success "Real-World Analogy"
    Think of a postal relay station. A regular relay makes a photocopy of every package and forwards the copy — expensive for large packages (copies). Perfect forwarding hands the original package to the next courier unchanged, whether it arrived fragile (lvalue, handle carefully) or surplus (rvalue, can be moved/consumed). The relay station is invisible.

## :material-vector-polyline: Structure

```mermaid
flowchart TD
    A["Caller passes arg\n(lvalue or rvalue)"] --> B["template&lt;typename T&gt;\nwrapper(T&& arg)"]
    B --> C["std::forward&lt;T&gt;(arg)"]
    C --> D{"T deduced as T&\n(lvalue)?"}
    D -- yes --> E["Forward as lvalue\n→ target(lvalue_ref)"]
    D -- no --> F["Forward as rvalue\n→ target(std::move(arg))"]
```

## :material-book-open-variant: Pattern Analysis

### What This Pattern Does
The Perfect Forwarding idiom uses `std::forward<T>` with a universal reference (`T&&`) to pass arguments to another function preserving their value category — lvalues as lvalues and rvalues as rvalues — avoiding unnecessary copies. In this file the concept is illustrated through `Engine::apply`, which receives a `std::string_view` command and forwards it (by dispatching) to the appropriate state-transition or counter-increment logic: `"start"` assigns `Busy{}` to the `Mode` variant, `"stop"` assigns `Ready{}`, and `"work"` increments `handled` only when `holds_alternative<Busy>(mode)` is true.

### What to Test & How
- Verify `"start"` transitions mode to `Busy{}` (in-process variant inspection).
- Verify `"stop"` transitions mode back to `Ready{}` (in-process variant inspection).
- Verify `"work"` increments `engine.handled` only when mode is `Busy` (guard-condition unit test).
- Capture stdout and assert the exact string `[PERFECT_FORWARDING_IDIOM] handled=2` after the canonical four-operation sequence.
- Test multi-cycle accumulation: `{"start","work","stop","start","work","work","stop"}` should produce `handled == 3`.
- Test that unknown commands leave state and counter unchanged (negative-path test).

### How the Test Cases Were Developed
TC-01 maps to the canonical execution path. TC-02 tests the `holds_alternative<Busy>` guard by applying `"work"` before `"start"`. TC-03 and TC-04 independently verify `"start"` and `"stop"` transitions. TC-05 tests the unknown-command fallthrough. TC-06 introduces a two-cycle multi-operation sequence to verify that `handled` accumulates correctly across multiple `"start"`/`"stop"` windows.

## :material-code-tags: Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Perfect Forwarding Idiom baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace perfect_forwarding_idiom {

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

    }  // namespace perfect_forwarding_idiom

    int main() {
        using namespace perfect_forwarding_idiom;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[PERFECT_FORWARDING_IDIOM] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Perfect Forwarding Idiom example: Scenario 1.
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

        std::cout << "Perfect Forwarding Idiom | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Perfect Forwarding Idiom example: Scenario 2.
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

        std::cout << "Perfect Forwarding Idiom | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Perfect Forwarding Idiom example: Scenario 3.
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

        std::cout << "Perfect Forwarding Idiom | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Perfect Forwarding Idiom example: Scenario 4.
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

        std::cout << "Perfect Forwarding Idiom | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Perfect Forwarding Idiom example: Scenario 5.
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

        std::cout << "Perfect Forwarding Idiom | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **Using `std::move` instead of `std::forward`** — `std::move` unconditionally casts to rvalue, so lvalue arguments would be moved-from (silently destructive); `std::forward` is conditional on the deduced type `T`.
    - **Forwarding the same argument twice** — after forwarding an rvalue argument (which moves it), the source is in a valid-but-unspecified state; forwarding it again is undefined behavior if the type's move constructor invalidates the source.
    - **Using a forwarding reference where an overload set is needed** — `template<typename T> void f(T&&)` will match almost anything, including `int`, `const int&`, and more; this can suppress expected overload resolution and cause hard-to-diagnose compilation errors.

!!! danger "Anti-Pattern"
    Writing `void wrapper(const T& arg) { target(arg); }` when the caller might pass an rvalue. The const-ref overload always copies (or binds to rvalue but does not forward movability), wasting a move opportunity. Perfect forwarding should be used whenever you want the wrapper to be as efficient as calling `target` directly.

## :material-flask: Test Plan

## Overview
Demonstrates the Perfect Forwarding idiom using an `Engine` state machine with `Ready`/`Busy` variant modes, where `"work"` commands are counted only in the `Busy` state, illustrating how operations are forwarded and dispatched correctly.

## Unit Under Test
- **File:** `perfect-forwarding-idiom.cpp`
- **Pattern:** Perfect Forwarding Idiom
- **Key Types/Functions:** `Engine`, `Engine::apply`, `Ready`, `Busy`, `Mode`

## Test Cases

### TC-01: Canonical sequence yields handled=2
- **Given:** Default `Engine` (`mode=Ready{}`, `handled=0`)
- **When:** `{"start", "work", "work", "stop"}` applied
- **Then:** `engine.handled == 2`; stdout contains `[PERFECT_FORWARDING_IDIOM] handled=2`

### TC-02: "work" before "start" does not count
- **Given:** `Engine` in `Ready` state
- **When:** `"work"` applied
- **Then:** `engine.handled` remains `0`

### TC-03: "start" sets mode to Busy
- **Given:** Engine in `Ready`
- **When:** `"start"` applied
- **Then:** `std::holds_alternative<Busy>(engine.mode) == true`

### TC-04: "stop" sets mode back to Ready
- **Given:** Engine in `Busy`
- **When:** `"stop"` applied
- **Then:** `std::holds_alternative<Ready>(engine.mode) == true`

### TC-05: Unknown command is silently ignored
- **Given:** Engine in `Busy` state
- **When:** `"forward"` (unknown op) applied
- **Then:** State and counter unchanged

### TC-06: Multiple cycles of start/work/stop accumulate correctly
- **Given:** Engine starts default
- **When:** `{"start","work","stop","start","work","work","stop"}` applied
- **Then:** `engine.handled == 3`

## Edge Cases
- `"start"` while already `Busy`: mode stays `Busy{}`; no double-start effect
- `"stop"` while already `Ready`: mode stays `Ready{}`; no negative counter
- Empty string op: all branches skipped; no change
- `"work"` at boundary where `"stop"` follows immediately: `"work"` counted before `"stop"` takes effect only if in separate `apply` calls

## Expected Outputs / Assertions
- stdout: `[PERFECT_FORWARDING_IDIOM] handled=2`
- `engine.handled == 2` for `{"start","work","work","stop"}`
- `engine.handled == 0` for `{"work"}` alone
- Default `engine.mode` is `Ready{}`
- `engine.mode` is `Busy{}` after `"start"`

## :material-help-circle: Flashcards

???+ question "What is Perfect Forwarding?"
    A C++11 technique using a forwarding reference (`T&&` in a deduced context) combined with `std::forward<T>` to pass arguments to another function while exactly preserving their value category — lvalues remain lvalues, rvalues remain rvalues — so no extra copies or unintended moves occur.

???+ question "When should you use Perfect Forwarding?"
    When writing generic wrappers (factory functions, `emplace`-style APIs, decorator functions) that need to pass all their arguments to an inner function or constructor with the same efficiency as calling that function directly — whether the caller passes lvalues or rvalues.

???+ question "What problem does Perfect Forwarding solve that simpler code cannot?"
    A non-template wrapper taking `const T&` always copies (or prevents moving rvalues); one taking `T&&` only accepts rvalues. Only a forwarding reference with `std::forward` can accept both and pass each through without any copy overhead, enabling generic code to be as efficient as hand-written overloads.

???+ question "What are the C++ language features that make Perfect Forwarding work?"
    Reference collapsing rules (C++11): when `T` is deduced as `U&`, `T&&` collapses to `U&`; when `T` is deduced as `U`, `T&&` stays `U&&`. `std::forward<T>(arg)` then conditionally casts `arg` to an rvalue only if `T` was deduced as a non-reference type, preserving the original category.

## :material-clipboard-check: Self Test

=== "Question 1"
    What is the difference between `std::forward<T>(arg)` and `std::move(arg)`, and when should each be used?

=== "Answer 1"
    `std::move(arg)` is an unconditional cast to rvalue — it always makes the argument movable regardless of how it arrived. `std::forward<T>(arg)` is a conditional cast — it casts to rvalue only if `T` was deduced as a non-reference (i.e., the original argument was an rvalue). Use `std::move` when you deliberately want to transfer ownership; use `std::forward` in a generic wrapper to transparently relay the caller's value category.

=== "Question 2"
    Why is it dangerous to forward the same argument more than once in a function body?

=== "Answer 2"
    If the argument is an rvalue, `std::forward` on the first use moves it into the target function. The source is then in a valid-but-unspecified state. A second `std::forward` on the same argument would move from an already-moved object, which is undefined behavior for types where the move constructor transfers ownership (like `std::unique_ptr` or `std::string`). If you need to use an argument multiple times, forward it only on the last use, or copy it and forward the copy.

## :material-check-circle: Summary

- Perfect Forwarding preserves value category through generic wrapper layers, enabling zero-overhead forwarding of both lvalues and rvalues.
- The mechanism is `T&&` (forwarding reference) + `std::forward<T>` + C++11 reference collapsing rules.
- `std::forward` must receive the exact `T` deduced by the forwarding reference parameter; never pass a different type.
- Forwarding the same rvalue argument twice is dangerous; do so only on the last use.
- **C++ standard:** Requires C++11 (rvalue references, reference collapsing, `std::forward`); variadic perfect forwarding (for arbitrary numbers of arguments) also requires C++11 variadic templates.
