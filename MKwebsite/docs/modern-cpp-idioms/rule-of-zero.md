# :material-numeric-0-circle: Rule of Zero Idiom

<div class="grid cards" markdown>
- :material-lightbulb-on: **Intuition** — Let the compiler generate all special members by delegating resource management entirely to RAII wrappers
- :material-vector-polyline: **Structure** — All data members are value types or RAII types; no user-defined destructor, copy, or move needed
- :material-alert: **Pitfall** — Adding a raw pointer member to a Rule-of-Zero class silently breaks it — you are now obligated to write the Rule of Five
- :material-check-circle: **Use When** — Designing classes whose members are already RAII types (`string`, `vector`, `unique_ptr`, `shared_ptr`) — the vast majority of application-level classes
</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    The Rule of Zero is the preferred default for C++ class design: if every data member already manages its own lifetime correctly (value types, smart pointers, RAII containers), then all five compiler-generated special members are correct for free. Writing them manually would only introduce bugs or bloat. Zero user-defined special members means zero opportunities for resource management errors.

!!! success "Real-World Analogy"
    Imagine an office team where every employee is already certified and self-managing (RAII members). The manager (your class) does not need to write a procedure for onboarding, training, or firing — every team member handles their own lifecycle. The manager's job description (class definition) is simple: just list who is on the team.

## :material-vector-polyline: Structure

```mermaid
classDiagram
    class Document {
        -string title
        -vector~Page~ pages
        -unique_ptr~Metadata~ meta
    }
    note for Document "No destructor defined\nNo copy/move defined\nAll 5 special members\ncompiler-generated\nand CORRECT"
    class Page {
        -string content
        -vector~Image~ images
    }
    Document "1" --> "*" Page : owns (via vector)
    Document --> "0..1" Metadata : owns (via unique_ptr)
```

## :material-book-open-variant: Pattern Analysis

### What This Pattern Does
The Rule of Zero states that classes which do not manage resources should declare none of the five special member functions, relying entirely on the compiler-generated defaults. In this file, `Engine` holds a `std::variant<Ready, Busy>` mode and an `int handled` counter with no user-defined destructor, copy constructor, copy assignment, move constructor, or move assignment — demonstrating that compiler-generated operations correctly copy the variant state and the counter. `Engine::apply` is the sole behaviour method, dispatching `"start"`, `"stop"`, and `"work"` commands.

### What to Test & How
- Verify `"start"` sets `std::holds_alternative<Busy>(engine.mode)` to `true` (in-process state inspection).
- Verify `"stop"` sets `std::holds_alternative<Ready>(engine.mode)` to `true` (in-process state inspection).
- Verify `"work"` increments `engine.handled` only when mode is `Busy` (guard-condition unit test).
- Capture stdout and assert the exact string `[RULE_OF_ZERO_IDIOM] handled=2` after the canonical four-operation sequence.
- Test compiler-generated copy construction: `Engine copy = original` must produce a fully independent copy with identical `mode` and `handled`.
- Verify default construction initialises `engine.handled == 0` and `mode == Ready{}` without any user-defined constructor.

### How the Test Cases Were Developed
TC-01 maps to the canonical execution path. TC-02 tests the `holds_alternative<Busy>` guard with `"work"` before `"start"`. TC-03 and TC-04 independently verify the two state transitions. TC-05 verifies default construction state — a key Rule-of-Zero requirement that compiler-generated defaults are correct. TC-06 exercises the compiler-generated copy constructor by constructing a copy and inspecting its state.

## :material-code-tags: Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Rule Of Zero Idiom baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace rule_of_zero_idiom {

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

    }  // namespace rule_of_zero_idiom

    int main() {
        using namespace rule_of_zero_idiom;

        Engine engine;
        constexpr std::array<std::string_view, 4> flow{};
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[RULE_OF_ZERO_IDIOM] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Rule Of Zero Idiom example: Scenario 1.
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

        std::cout << "Rule Of Zero Idiom | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Rule Of Zero Idiom example: Scenario 2.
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

        std::cout << "Rule Of Zero Idiom | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Rule Of Zero Idiom example: Scenario 3.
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

        std::cout << "Rule Of Zero Idiom | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Rule Of Zero Idiom example: Scenario 4.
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

        std::cout << "Rule Of Zero Idiom | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Rule Of Zero Idiom example: Scenario 5.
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

        std::cout << "Rule Of Zero Idiom | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **Adding a raw pointer member** — a single `T* ptr` member in a Rule-of-Zero class immediately breaks it; the compiler-generated copy will shallow-copy the pointer and the destructor will not free it. Switch to `unique_ptr<T>` or `shared_ptr<T>`.
    - **Defining a virtual destructor to enable polymorphism** — adding `virtual ~MyBase() = default;` to a Rule-of-Zero base suppresses move generation in C++11 (it is a user-defined destructor even if defaulted). Use `= default` explicitly for all five in the class body, or use `= default` in the `.cpp` to keep the header clean while restoring moves.
    - **Inheriting from a base that owns resources** — if the base class has Rule-of-Five semantics, the derived class may still be Rule-of-Zero — but only if it adds no raw resource members of its own.

!!! danger "Anti-Pattern"
    Writing `MyClass(const MyClass&) = default; MyClass& operator=(const MyClass&) = default; ~MyClass() = default;` explicitly when all members are already RAII types. This is redundant (the compiler generates the same thing), but — worse — it can suppress move operations in C++11, silently converting efficient moves to expensive copies.

## :material-flask: Test Plan

## Overview
Demonstrates the Rule of Zero idiom using an `Engine` state machine whose `Ready`/`Busy` variant modes and `handled` counter are managed entirely by compiler-generated special member functions, requiring no user-defined destructor, copy, or move operations.

## Unit Under Test
- **File:** `rule-of-zero-idiom.cpp`
- **Pattern:** Rule of Zero Idiom
- **Key Types/Functions:** `Engine`, `Engine::apply`, `Ready`, `Busy`, `Mode`

## Test Cases

### TC-01: Canonical four-op sequence produces handled=2
- **Given:** Default `Engine` (`mode=Ready{}`, `handled=0`)
- **When:** `{"start", "work", "work", "stop"}` applied
- **Then:** `engine.handled == 2`; stdout contains `[RULE_OF_ZERO_IDIOM] handled=2`

### TC-02: "work" in Ready state does not increment counter
- **Given:** `Engine` in default `Ready` state
- **When:** `"work"` applied
- **Then:** `engine.handled == 0`

### TC-03: "start" transitions to Busy
- **Given:** Engine in `Ready`
- **When:** `"start"` applied
- **Then:** `std::holds_alternative<Busy>(engine.mode) == true`

### TC-04: "stop" transitions back to Ready
- **Given:** Engine in `Busy`
- **When:** `"stop"` applied
- **Then:** `std::holds_alternative<Ready>(engine.mode) == true`

### TC-05: Default construction initialises Engine correctly
- **Given:** `Engine engine;`
- **When:** State inspected immediately
- **Then:** `engine.handled == 0` and `std::holds_alternative<Ready>(engine.mode) == true`

### TC-06: Engine is copyable via compiler-generated copy constructor
- **Given:** `Engine original` with `mode=Busy{}` and `handled=3`
- **When:** `Engine copy = original`
- **Then:** `copy.mode` holds `Busy{}` and `copy.handled == 3`

## Edge Cases
- Self-assignment: `engine = engine` — compiler-generated copy assignment handles this correctly
- Move construction: `Engine moved = std::move(engine)` — moved-from engine is in valid but unspecified state
- Destruction after `"start"`: variant destructor cleans up `Busy{}` cleanly
- Zero operations applied: `engine.handled == 0` and mode is `Ready{}`

## Expected Outputs / Assertions
- stdout: `[RULE_OF_ZERO_IDIOM] handled=2`
- `engine.handled == 2` after canonical sequence
- `engine.handled == 0` after only `{"work"}` with no `"start"`
- Default `engine.mode` is `Ready{}`
- `engine.mode` is `Busy{}` after `"start"`

## :material-help-circle: Flashcards

???+ question "What is the Rule of Zero?"
    A C++ design guideline that says: if a class has no raw resource management responsibilities, it should define none of the five special member functions, relying entirely on compiler-generated defaults. This is achievable by ensuring all members are themselves RAII types that handle their own lifecycle.

???+ question "When should you use Rule of Zero?"
    For the majority of application-level classes: any class whose data members are `std::string`, `std::vector`, `std::unique_ptr`, `std::shared_ptr`, or other RAII types. The compiler-generated special members will be correct, efficient, and free of bugs.

???+ question "What problem does Rule of Zero solve that simpler code cannot?"
    Manually written special members are a common source of subtle bugs (shallow copies, double-frees, missed moves). Rule of Zero eliminates these bugs entirely by ensuring no manual resource management exists — there is nothing to get wrong.

???+ question "What are the C++ language features that make Rule of Zero work?"
    Compiler-generated special member functions (the compiler synthesizes correct copy/move/destroy for classes with all well-behaved members), member-wise operations (copy/move is member-wise, so all members get their own correct copy/move called), and RAII wrappers in the standard library that provide correct ownership semantics for every common resource type.

## :material-clipboard-check: Self Test

=== "Question 1"
    How does the Rule of Zero relate to the Rule of Five — are they in conflict?

=== "Answer 1"
    They are complementary, not conflicting. Rule of Zero says: "Prefer designing classes that need none of the five." Rule of Five says: "If you must manage a resource directly (the exception), define all five correctly." Together they form a complete policy: default to Zero; fall back to Five only when you are explicitly writing a low-level resource-owning type (like `unique_ptr` itself).

=== "Question 2"
    Why can declaring a virtual destructor as `= default` in the class body break move semantics in C++11?

=== "Answer 2"
    In C++11, a user-declared destructor — even one that is `= default` — suppresses the compiler-generated move constructor and move assignment operator. The class then falls back to copies wherever moves would have been used. The fix is to explicitly `= default` all five in the class body (if you need a virtual destructor), or to define the virtual destructor in the `.cpp` file using `= default` there, which avoids triggering the suppression at the class definition site.

## :material-check-circle: Summary

- Rule of Zero is the preferred default: design classes so the compiler can generate all five special members correctly.
- Achieved by using RAII member types (`unique_ptr`, `vector`, `string`) instead of raw handles.
- Adding any raw resource member (raw pointer, fd, handle) immediately violates Rule of Zero and requires Rule of Five.
- A user-declared destructor (even `= default`) suppresses move generation in C++11 — be explicit about moves when adding virtual destructors.
- **C++ standard:** Rule of Zero is a C++11 best practice enabled by `unique_ptr`, `shared_ptr`, and the move-semantics era; the term was coined by R. Martinho Fernandes around 2012.
