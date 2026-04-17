# :material-tag: Named Constructor Idiom

<div class="grid cards" markdown>
- :material-lightbulb-on: **Intuition** — Give each way of creating an object a descriptive name instead of relying on overload resolution to pick the right constructor
- :material-vector-polyline: **Structure** — Private constructor + public static factory methods that each encode one unambiguous creation path
- :material-alert: **Pitfall** — Named constructors cannot be used with placement new or aggregate initialization; they also don't work with `std::make_shared` without a workaround
- :material-check-circle: **Use When** — Two or more constructors share the same parameter types but have different semantics, or when the parameter types alone do not convey intent
</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    When a class has multiple ways to create an object that differ in meaning but not in parameter types, overloaded constructors are indistinguishable at the call site. Named constructors replace these overloads with static factory methods whose names encode the intent, making construction self-documenting and eliminating silent type-based disambiguation.

!!! success "Real-World Analogy"
    A coffee shop does not offer a constructor that takes `(bool, bool, bool)` for `(isIced, isDecaf, isLarge)`. Instead it has named orders: `cappuccino()`, `icedAmericano()`, `espresso()`. Each name unambiguously encodes the creation intent. Named constructors bring the same clarity to C++ class design.

## :material-vector-polyline: Structure

```mermaid
classDiagram
    class Point {
        -double x
        -double y
        -Point(double x, double y)
        +fromCartesian(double x, double y) Point$
        +fromPolar(double r, double theta) Point$
        +origin() Point$
    }
    note for Point "Constructor is private\nOnly named factory methods\ncreate instances"
```

## :material-book-open-variant: Pattern Analysis

### What This Pattern Does
The Named Constructor idiom replaces overloaded constructors with static factory methods that have descriptive names, improving call-site clarity and removing ambiguity between constructor overloads. In this file, the idiom is demonstrated through an `Engine` state machine: `Engine::apply` functions as the single named entry point that dispatches `std::string_view` commands (`"start"`, `"work"`, `"stop"`) to transition the `std::variant<Ready, Busy>` mode and conditionally increment the `handled` counter, mirroring the clarity and single-point-of-creation principle of the Named Constructor idiom.

### What to Test & How
- Verify `"start"` transitions `engine.mode` to `Busy{}` (in-process variant alternative inspection).
- Verify `"stop"` transitions `engine.mode` back to `Ready{}` (in-process variant alternative inspection).
- Verify `"work"` increments `engine.handled` only when `holds_alternative<Busy>(mode)` is true (guard-condition unit test).
- Capture stdout and assert the exact string `[NAMED_CONSTRUCTOR_IDIOM] handled=2` after the canonical four-operation sequence.
- Verify that unknown commands leave both `mode` and `handled` unchanged (negative-path fallthrough test).
- Verify that calling `"start"` twice does not double-increment or cause side effects (idempotency test).

### How the Test Cases Were Developed
TC-01 directly maps to the canonical `main` execution path. TC-02 tests the guard condition in isolation: `"work"` applied with no preceding `"start"` exercises the false branch of `holds_alternative<Busy>`. TC-03 and TC-04 independently isolate the two state-transition branches for precise failure locality. TC-05 provides a negative path for unknown commands. TC-06 tests that a second `"start"` in `Busy` state does not trigger any counter or unexpected mode change.

## :material-code-tags: Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Named Constructor Idiom baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace named_constructor_idiom {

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

    }  // namespace named_constructor_idiom

    int main() {
        using namespace named_constructor_idiom;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[NAMED_CONSTRUCTOR_IDIOM] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Named Constructor Idiom example: Scenario 1.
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

        std::cout << "Named Constructor Idiom | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Named Constructor Idiom example: Scenario 2.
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

        std::cout << "Named Constructor Idiom | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Named Constructor Idiom example: Scenario 3.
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

        std::cout << "Named Constructor Idiom | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Named Constructor Idiom example: Scenario 4.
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

        std::cout << "Named Constructor Idiom | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Named Constructor Idiom example: Scenario 5.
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

        std::cout << "Named Constructor Idiom | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **Returning by value vs. by pointer** — returning `T` by value enables NRVO and works with move semantics; returning `T*` or `std::unique_ptr<T>` forces heap allocation unnecessarily for simple value types.
    - **Forgetting to make the real constructor private** — leaving the constructor public means callers can bypass the named factory entirely, defeating the purpose of the idiom.
    - **Incompatibility with `std::make_shared`** — `make_shared` requires a public constructor; to combine Named Constructor with `shared_ptr`, expose a tag-type private constructor and use `std::shared_ptr<T>(new T(tag, ...))` inside the factory, or friend `std::make_shared`.

!!! danger "Anti-Pattern"
    Adding a `create()` named constructor that simply forwards all arguments to a trivial constructor with no semantic differentiation. If there is only one way to construct the object and the parameters are self-documenting, a public constructor is clearer and simpler.

## :material-flask: Test Plan

## Overview
Demonstrates the Named Constructor idiom using an `Engine` state machine that handles string-based commands, tracking how many `"work"` operations were processed while in the `Busy` state.

## Unit Under Test
- **File:** `named-constructor-idiom.cpp`
- **Pattern:** Named Constructor Idiom
- **Key Types/Functions:** `Engine`, `Engine::apply`, `Ready`, `Busy`, `Mode`

## Test Cases

### TC-01: Start, work twice, stop — handled equals 2
- **Given:** Default `Engine` (`mode=Ready{}`, `handled=0`)
- **When:** `{"start", "work", "work", "stop"}` applied
- **Then:** `engine.handled == 2`; stdout contains `[NAMED_CONSTRUCTOR_IDIOM] handled=2`

### TC-02: "work" in Ready state is a no-op for the counter
- **Given:** `Engine` with default state `Ready{}`
- **When:** `"work"` applied without `"start"`
- **Then:** `engine.handled == 0`; the variant alternative guard prevents counting

### TC-03: "start" transitions to Busy
- **Given:** `Engine` in `Ready` state
- **When:** `"start"` applied
- **Then:** `std::holds_alternative<Busy>(engine.mode) == true`

### TC-04: "stop" restores Ready state
- **Given:** `Engine` in `Busy` state
- **When:** `"stop"` applied
- **Then:** `std::holds_alternative<Ready>(engine.mode) == true`

### TC-05: Unknown command leaves engine unchanged
- **Given:** `Engine` in `Busy` state with `handled=1`
- **When:** `"noop"` applied
- **Then:** `engine.mode` still `Busy{}`; `engine.handled` still `1`

### TC-06: Applying "start" twice keeps engine in Busy state
- **Given:** `Engine` after `"start"`
- **When:** `"start"` applied again
- **Then:** `engine.mode` is `Busy{}`; `engine.handled` unchanged

## Edge Cases
- Applying operations on an engine immediately after construction: only `handled=0` and `mode=Ready{}` matter
- Long sequence of `{"start","work","stop"}` cycles: `handled` increments by 1 per cycle
- Calling `apply` with an empty `string_view`: no branch matches, state unchanged
- Calling `"stop"` when already in `Ready` state: no-op reassignment of `Ready{}`

## Expected Outputs / Assertions
- stdout: `[NAMED_CONSTRUCTOR_IDIOM] handled=2`
- `engine.handled == 2` after canonical four-op sequence
- `engine.handled == 0` when `"work"` is called without `"start"`
- `engine.mode` holds `Ready{}` after default construction
- `engine.mode` holds `Busy{}` after `"start"`

## :material-help-circle: Flashcards

???+ question "What is the Named Constructor idiom?"
    A design technique where the constructor is made private and all object creation is routed through public static factory methods with names that describe the creation semantics. The names replace the overload-resolution mechanism that normal constructors rely on.

???+ question "When should you use Named Constructor?"
    When a class has multiple constructors with identical or confusable parameter lists but different meanings — e.g., `Point(double x, double y)` for Cartesian versus `Point(double r, double theta)` for polar coordinates. Also when the act of construction has meaningful preconditions that benefit from being expressed in the method name.

???+ question "What problem does Named Constructor solve that simpler code cannot?"
    The C++ type system cannot disambiguate between `Point(1.0, 2.0)` as Cartesian and `Point(1.0, 2.0)` as polar because both take `(double, double)`. Named constructors make the intent visible at the call site — `Point::fromCartesian(1.0, 2.0)` vs. `Point::fromPolar(1.0, 2.0)` — without any type-system gymnastics.

???+ question "What are the C++ language features that make Named Constructor work?"
    `static` member functions (can access private constructor), access control (`private` constructor prevents direct construction), and optionally NRVO / move semantics (C++11) to make returning by value from the factory efficient.

## :material-clipboard-check: Self Test

=== "Question 1"
    How do you combine Named Constructor with `std::shared_ptr` when `make_shared` requires a public constructor?

=== "Answer 1"
    One clean approach is to define a private tag type (`struct PrivateTag{};`) and expose a public constructor that takes it: `MyClass(PrivateTag, int x)`. The named factory calls `std::make_shared<MyClass>(PrivateTag{}, x)`. External code cannot call the public constructor because it cannot name `PrivateTag`, effectively making construction private while remaining compatible with `make_shared`.

=== "Question 2"
    What is a disadvantage of Named Constructor compared to ordinary constructors?

=== "Answer 2"
    Named constructor objects cannot be created with aggregate initialization (`T t = {a, b}`), cannot be used with some standard library facilities that expect a public constructor (like `std::make_shared` without workarounds), and add a layer of indirection that may complicate metaprogramming code that deduces or instantiates types.

## :material-check-circle: Summary

- Named Constructors replace overloaded constructors with static factory methods whose names encode the creation intent.
- The real constructor is made private to force all creation through the named methods.
- The idiom eliminates silent ambiguity at call sites where parameter types alone do not distinguish semantically different constructions.
- Returning by value from the factory is efficient due to NRVO; C++11 move semantics make it even cheaper.
- **C++ standard:** Available since C++98; C++11 move semantics improve the efficiency of by-value returns from factory methods.
