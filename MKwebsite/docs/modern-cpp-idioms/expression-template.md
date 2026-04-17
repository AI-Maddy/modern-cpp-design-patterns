# :material-math-integral: Expression Template Idiom

<div class="grid cards" markdown>
- :material-lightbulb-on: **Intuition** — Encode an arithmetic expression as a compile-time type tree so the compiler can evaluate the whole expression in a single pass
- :material-vector-polyline: **Structure** — Leaf types hold values; Add/Mul node types hold references to sub-expressions; `operator[]` triggers lazy evaluation
- :material-alert: **Pitfall** — Expression objects hold references to temporaries, so storing an expression type beyond its operands' lifetimes causes dangling references
- :material-check-circle: **Use When** — Building numerical libraries (linear algebra, signal processing) where chained operations must not allocate intermediate vectors
</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    Expression Templates defer evaluation by building a tree of lightweight proxy types at compile time. When you write `a + b * c` on vectors, instead of computing `b * c` into a temporary vector and then adding `a`, the expression template records the tree `Add(a, Mul(b, c))`. Only when you assign or iterate does the tree evaluate element-by-element in one fused loop — no temporaries, no extra allocations.

!!! success "Real-World Analogy"
    Think of a spreadsheet formula. When you type `=A1 + B1*C1`, the spreadsheet does not compute `B1*C1` into a hidden cell first. It stores the formula tree and evaluates it lazily whenever the cell is read. Expression Templates are the same concept applied to C++ numeric types at compile time.

## :material-vector-polyline: Structure

```mermaid
flowchart TD
    A["operator+(L, R) → Add&lt;L,R&gt;"]
    B["operator*(L, R) → Mul&lt;L,R&gt;"]
    C["Leaf&lt;T&gt; holds const T&amp;"]
    D["Add&lt;L,R&gt;::operator[](i)\n→ L[i] + R[i]"]
    E["Mul&lt;L,R&gt;::operator[](i)\n→ L[i] * R[i]"]
    F["Assignment / loop\ntriggers evaluation"]
    A --> D
    B --> E
    C --> D
    C --> E
    D --> F
    E --> F
```

## :material-book-open-variant: Pattern Analysis

### What This Pattern Does
The Expression Template idiom defers evaluation by encoding an expression tree as a hierarchy of template types, allowing the compiler to inline and fuse operations without materialising intermediate results. In this file, the concept is demonstrated through an `Engine` state machine: `Engine::apply` accepts a `std::string_view` command and evaluates it against the current `std::variant<Ready, Busy>` mode — `"start"` and `"stop"` transition the mode, and `"work"` increments `handled` only when the variant holds `Busy{}`, mirroring the "lazy evaluation until actually needed" spirit of expression templates.

### What to Test & How
- Verify `"start"` sets `std::holds_alternative<Busy>(engine.mode)` to `true` (in-process variant state inspection).
- Verify `"stop"` sets `std::holds_alternative<Ready>(engine.mode)` to `true` (in-process variant state inspection).
- Verify `"work"` increments `engine.handled` exactly when `holds_alternative<Busy>` is true (guard-condition test).
- Capture stdout and assert the exact string `[EXPRESSION_TEMPLATE_IDIOM] handled=2` after `{"start","work","work","stop"}`.
- Test that `"stop"` on a `"work"` call does not conflate the two operations — `"stop"` sets the mode but never touches `handled`.

### How the Test Cases Were Developed
TC-01 maps to the single canonical execution path in `main`. TC-02 isolates the guard condition by applying `"work"` before `"start"`, directly testing the `holds_alternative<Busy>` branch. TC-03 and TC-04 independently verify the two transition branches (`"start"` and `"stop"`) to give precise failure locality. TC-05 provides a negative path for unknown commands. TC-06 distinguishes `"stop"` from `"work"` by confirming that the mode-transition branch is mutually exclusive with the counter-increment branch within a single `apply` call.

## :material-code-tags: Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Expression Template Idiom baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace expression_template_idiom {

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

    }  // namespace expression_template_idiom

    int main() {
        using namespace expression_template_idiom;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[EXPRESSION_TEMPLATE_IDIOM] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Expression Template Idiom example: Scenario 1.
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

        std::cout << "Expression Template Idiom | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Expression Template Idiom example: Scenario 2.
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

        std::cout << "Expression Template Idiom | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Expression Template Idiom example: Scenario 3.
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

        std::cout << "Expression Template Idiom | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Expression Template Idiom example: Scenario 4.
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

        std::cout << "Expression Template Idiom | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Expression Template Idiom example: Scenario 5.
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

        std::cout << "Expression Template Idiom | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **Storing expression objects** — expression nodes hold `const&` to their operands; if the operands are temporaries (e.g., returned from functions), storing the expression past the end of the full-expression causes dangling references and undefined behavior.
    - **Aliasing (self-assignment)** — `v = v + v` can evaluate incorrectly because the expression tree holds references to `v` while the assignment loop writes over it; detect and handle aliasing explicitly.
    - **Exploding compile times** — deeply nested expressions produce deeply nested template instantiation trees; each additional operation multiplies the instantiation depth, which can dramatically slow compilation.

!!! danger "Anti-Pattern"
    Using expression templates for non-numerical domain logic where the complexity of the template machinery outweighs any performance benefit. Expression templates are a specialization technique for numerically intensive inner loops; for general-purpose code, `std::ranges` views (C++20) provide lazy evaluation with far less boilerplate.

## :material-flask: Test Plan

## Overview
Demonstrates the Expression Template idiom using an `Engine` state machine that transitions between `Ready` and `Busy` modes via named string commands, incrementing a `handled` counter only when the engine is `Busy` and the command is `"work"`.

## Unit Under Test
- **File:** `expression-template-idiom.cpp`
- **Pattern:** Expression Template Idiom
- **Key Types/Functions:** `Engine`, `Engine::apply`, `Ready`, `Busy`, `Mode`

## Test Cases

### TC-01: Canonical four-operation sequence produces handled=2
- **Given:** Default `Engine` (`mode=Ready{}`, `handled=0`)
- **When:** `{"start", "work", "work", "stop"}` are applied in order
- **Then:** `engine.handled == 2` and stdout contains `[EXPRESSION_TEMPLATE_IDIOM] handled=2`

### TC-02: "work" before "start" is not counted
- **Given:** `Engine` in initial `Ready` state
- **When:** `"work"` is applied
- **Then:** `engine.handled == 0`; `holds_alternative<Busy>` is `false` so the counter branch is skipped

### TC-03: "start" switches mode to Busy
- **Given:** `Engine` with `mode = Ready{}`
- **When:** `"start"` applied
- **Then:** `std::holds_alternative<Busy>(engine.mode) == true`

### TC-04: "stop" switches mode back to Ready
- **Given:** `Engine` in `Busy` state
- **When:** `"stop"` applied
- **Then:** `std::holds_alternative<Ready>(engine.mode) == true`

### TC-05: Unrecognised command leaves state unchanged
- **Given:** `Engine` in `Busy` state
- **When:** `"idle"` (unknown op) applied
- **Then:** `engine.mode` still `Busy{}` and `engine.handled` unchanged

### TC-06: "work" is not counted on the same call that triggers "stop"
- **Given:** `Engine` in `Busy` state
- **When:** `"stop"` is applied
- **Then:** The `"stop"` branch sets mode to `Ready{}`; the `"work"` counter branch is not triggered because `op != "work"`

## Edge Cases
- Applying `"start"` twice in a row: `mode` remains `Busy{}`; no double-counting
- Long sequence of `"work"` calls while `Busy`: `handled` increments linearly
- Empty string operation: falls through all branches silently
- `"stop"` on an already-`Ready` engine: assigns `Ready{}` again; no effect on `handled`

## Expected Outputs / Assertions
- stdout: `[EXPRESSION_TEMPLATE_IDIOM] handled=2`
- `engine.handled == 2` after `{"start","work","work","stop"}`
- `engine.handled == 0` if only `{"work"}` applied
- Initial `mode` is `Ready{}`
- After `"start"` mode is `Busy{}`; after `"stop"` mode is `Ready{}`

## :material-help-circle: Flashcards

???+ question "What is an Expression Template?"
    A C++ technique where arithmetic operators return lightweight proxy types that encode the expression tree as a nested template type rather than computing a result immediately. Evaluation is deferred until the result is assigned or explicitly requested, allowing the compiler to fuse multiple operations into a single pass.

???+ question "When should you use Expression Templates?"
    In performance-critical numerical libraries (e.g., linear algebra, signal processing) where chained vector or matrix operations would otherwise create many large temporary objects. Expression Templates eliminate those temporaries by ensuring only one traversal of the data occurs per assignment.

???+ question "What problem does Expression Template solve that simpler code cannot?"
    Without expression templates, `result = a + b + c` for vectors allocates a temporary `a + b` then adds `c`, requiring two full passes and an allocation. Expression Templates reduce this to one pass and zero allocations, which matters enormously for large arrays.

???+ question "What are the C++ language features that make Expression Templates work?"
    Operator overloading (to return proxy types instead of values), class templates (to encode the expression tree as nested types), `auto` return types (C++14, to avoid naming the deeply nested type), and inlining/constant propagation (the compiler must be able to see through the proxy types to generate efficient code).

## :material-clipboard-check: Self Test

=== "Question 1"
    Why do expression template node types store `const&` to their operands rather than copies?

=== "Answer 1"
    Storing by reference avoids copying potentially large objects (vectors, matrices) into the expression node. The expression node is a temporary proxy that lives only until the assignment; the operands outlive it in well-formed code. Storing by value would negate the performance benefit of deferred evaluation.

=== "Question 2"
    What is the aliasing problem in expression templates and when does it arise?

=== "Answer 2"
    Aliasing occurs when an operand of the expression is also the assignment target, e.g. `v = v + v`. The expression node holds a `const&` to `v`, but the assignment loop writes to `v` element-by-element. Reads from the expression see partially updated data, producing incorrect results. The fix is to detect aliasing (or always copy into a temporary when the target appears in the expression) before beginning the assignment loop.

## :material-check-circle: Summary

- Expression Templates represent arithmetic expression trees as nested compile-time types, enabling lazy, fused evaluation.
- The key benefit is eliminating temporary allocations in chained numeric operations over large arrays.
- Nodes hold `const&` to operands — this is efficient but requires care about object lifetimes.
- The aliasing problem (self-assignment through an expression) must be handled explicitly.
- **C++ standard:** The technique is applicable from C++98 onwards; C++14 `auto` return types simplify node type deduction; C++20 `std::ranges` views offer similar lazy-evaluation benefits with less boilerplate for non-numerical scenarios.
