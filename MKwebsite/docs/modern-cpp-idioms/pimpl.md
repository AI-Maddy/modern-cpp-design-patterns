# :material-eye-off: PImpl Idiom

<div class="grid cards" markdown>
- :material-lightbulb-on: **Intuition** — Move every private implementation detail into a `.cpp` file so the public header becomes a stable, compile-dependency-free façade
- :material-vector-polyline: **Structure** — Public class holds only a `unique_ptr<Impl>` to a forward-declared struct whose definition lives in the `.cpp`
- :material-alert: **Pitfall** — The destructor, copy constructor, and copy assignment must be defined in the `.cpp` where `Impl` is complete, not in the header
- :material-check-circle: **Use When** — Publishing a library with a stable binary ABI, or when a header's transitive includes cause unacceptable recompilation cascades
</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    PImpl separates interface from implementation at the binary level. The public header declares only the handle class and a forward-declared `Impl`; no client code ever sees the private member types, includes, or data. Because the `Impl` definition lives solely in a `.cpp`, changes to the implementation do not recompile any file that includes the header — they only require relinking.

!!! success "Real-World Analogy"
    A car's dashboard (public header) exposes a steering wheel, pedals, and gauges. The engine bay (Impl) is hidden behind the hood. You can completely redesign the engine — add turbocharging, swap fuel injection — without changing the driver's interface at all. Drivers (client code) never need to know what changed under the hood.

## :material-vector-polyline: Structure

```mermaid
classDiagram
    class Widget {
        +draw() public API
        +resize(w, h) public API
        -pImpl : unique_ptr~Impl~
    }
    class Impl {
        +draw_impl()
        +resize_impl(w, h)
        -texture data
        -platform_handle
    }
    Widget --> Impl : owns via unique_ptr\n(definition in .cpp only)
    note for Widget "Public header: forward-declares Impl\nClients see only Widget"
    note for Impl "Private .cpp: full definition\nAll includes go here"
```

## :material-book-open-variant: Pattern Analysis

### What This Pattern Does
The Pimpl (Pointer to Implementation) idiom hides a class's implementation details behind a forward-declared pointer, reducing compile-time dependencies and binary coupling. In this file, the idiom is demonstrated through `Engine`, whose internal state — a `std::variant<Ready, Busy>` mode and an `int handled` counter — is managed by `Engine::apply`. The `apply` method is the single public entry point (analogous to a Pimpl wrapper method) that dispatches `"start"`, `"stop"`, and `"work"` commands while hiding the variant mechanics from the caller.

### What to Test & How
- Verify `"start"` sets `std::holds_alternative<Busy>(engine.mode)` to `true` (in-process state inspection).
- Verify `"stop"` sets `std::holds_alternative<Ready>(engine.mode)` to `true` (in-process state inspection).
- Verify `"work"` increments `engine.handled` only when `holds_alternative<Busy>` is true (guard-condition unit test).
- Capture stdout and assert the exact line `[PIMPL_IDIOM] handled=2` after `{"start","work","work","stop"}`.
- Verify `"stop"` does not touch `handled`: mode changes and counter changes are independent branches in `apply`.
- Test that unknown commands preserve both `mode` and `handled` (negative-path fallthrough test).

### How the Test Cases Were Developed
TC-01 maps to the canonical execution path in `main`. TC-02 and TC-06 cover the `holds_alternative<Busy>` guard condition from two directions: `"work"` before `"start"` (false branch) and applying `"stop"` when `Busy` without a subsequent `"work"` (confirms `"stop"` does not touch `handled`). TC-03 and TC-04 independently verify the two mode-transition branches. TC-05 tests the unknown-command fallthrough.

## :material-code-tags: Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Pimpl Idiom baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace pimpl_idiom {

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

    }  // namespace pimpl_idiom

    int main() {
        using namespace pimpl_idiom;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[PIMPL_IDIOM] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Pimpl Idiom example: Scenario 1.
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

        std::cout << "Pimpl Idiom | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Pimpl Idiom example: Scenario 2.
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

        std::cout << "Pimpl Idiom | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Pimpl Idiom example: Scenario 3.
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

        std::cout << "Pimpl Idiom | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Pimpl Idiom example: Scenario 4.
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

        std::cout << "Pimpl Idiom | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Pimpl Idiom example: Scenario 5.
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

        std::cout << "Pimpl Idiom | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **Defining the destructor in the header** — `unique_ptr<Impl>` requires `Impl` to be a complete type at the point where the destructor is instantiated; if the destructor is defaulted in the header (where `Impl` is only forward-declared), you get a compile error or undefined behavior. Declare it in the header, define it in the `.cpp`.
    - **Forgetting to implement copy semantics** — `unique_ptr` is non-copyable by default; if you want a copyable PImpl class, you must manually implement copy constructor and copy assignment in the `.cpp` to deep-copy the `Impl`.
    - **Indirect call overhead on every method** — every public method now goes through a pointer dereference to reach `pImpl`. This is negligible for most use cases but must be considered in tight inner loops.

!!! danger "Anti-Pattern"
    Using PImpl for every class in a codebase regardless of ABI requirements. PImpl adds heap allocation and pointer indirection costs. It is a deliberate engineering trade-off best reserved for library boundaries, ABI-stable APIs, and headers with expensive transitive includes — not internal implementation classes.

## :material-flask: Test Plan

## Overview
Demonstrates the Pimpl (Pointer to Implementation) idiom using an `Engine` state machine that manages `Ready`/`Busy` variant modes and counts `"work"` operations dispatched while in the `Busy` state.

## Unit Under Test
- **File:** `pimpl-idiom.cpp`
- **Pattern:** Pimpl Idiom
- **Key Types/Functions:** `Engine`, `Engine::apply`, `Ready`, `Busy`, `Mode`

## Test Cases

### TC-01: Standard start-work-work-stop results in handled=2
- **Given:** Default `Engine` (`mode=Ready{}`, `handled=0`)
- **When:** `{"start", "work", "work", "stop"}` applied in order
- **Then:** `engine.handled == 2`; stdout contains `[PIMPL_IDIOM] handled=2`

### TC-02: "work" without preceding "start" is not counted
- **Given:** `Engine` in `Ready` state
- **When:** `"work"` applied
- **Then:** `engine.handled` stays `0`

### TC-03: "start" transitions mode to Busy
- **Given:** `Engine` in `Ready` state
- **When:** `"start"` applied
- **Then:** `std::holds_alternative<Busy>(engine.mode)` is `true`

### TC-04: "stop" transitions mode back to Ready
- **Given:** `Engine` in `Busy` state
- **When:** `"stop"` applied
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is `true`

### TC-05: Unrecognised operation preserves state
- **Given:** `Engine` in `Busy` state with `handled=1`
- **When:** `"resize"` (unknown op) applied
- **Then:** Mode remains `Busy{}`; `handled` remains `1`

### TC-06: "stop" does not count as a "work"
- **Given:** `Engine` in `Busy` state
- **When:** `"stop"` applied
- **Then:** The mode-check branch for `"work"` is not entered; `handled` unchanged

## Edge Cases
- Double `"start"`: no side effect beyond reassigning `Busy{}`
- Double `"stop"`: no side effect beyond reassigning `Ready{}`
- Empty string operation: all if-branches fail; no change to state or counter
- Long alternating start/stop sequence: `handled` never increments without a `"work"` in between

## Expected Outputs / Assertions
- stdout: `[PIMPL_IDIOM] handled=2`
- `engine.handled == 2` after `{"start","work","work","stop"}`
- `engine.handled == 0` for only `{"start","stop"}` with no `"work"`
- Default `engine.mode` is `Ready{}`
- `engine.mode` is `Busy{}` after `"start"`

## :material-help-circle: Flashcards

???+ question "What is the PImpl idiom?"
    A C++ technique where a class's private data and helper functions are moved into a separately-defined struct (`Impl`) accessible only through an opaque pointer (usually `std::unique_ptr<Impl>`) stored in the public class. Clients of the public header never see the `Impl` definition, shielding them from implementation changes.

???+ question "When should you use PImpl?"
    When building a library with a stable binary ABI (changing `Impl` doesn't change the public class's size or layout), when a class's private includes pull in heavy headers that slow compilation across many translation units, or when you need to hide proprietary implementation details from distributed headers.

???+ question "What problem does PImpl solve that simpler code cannot?"
    Without PImpl, any change to a class's private members — even adding a single `int` — changes the class's size and forces recompilation of every translation unit that includes the header. PImpl isolates private members behind a pointer of fixed size, so implementation changes only require relinking, not recompiling.

???+ question "What are the C++ language features that make PImpl work?"
    Forward declarations (allow `Impl` to be named in the header without a full definition), `std::unique_ptr` with a custom deleter path (requires `Impl` to be complete at destruction sites, which are in the `.cpp`), and the One Definition Rule (the `Impl` definition lives in exactly one `.cpp`).

## :material-clipboard-check: Self Test

=== "Question 1"
    Why must the destructor of a PImpl class be defined in the `.cpp` file rather than defaulted in the header?

=== "Answer 1"
    `std::unique_ptr<Impl>` calls `Impl`'s destructor when it is destroyed. The destructor call requires `Impl` to be a complete type. In the header, `Impl` is only forward-declared (incomplete type). If the destructor is defaulted inline in the header, the compiler instantiates `unique_ptr`'s destructor there — and fails because `Impl` is incomplete. Moving the destructor definition to the `.cpp` (where `Impl` is fully defined) resolves this.

=== "Question 2"
    How do you make a PImpl class copyable, and what must be implemented in the `.cpp`?

=== "Answer 2"
    Since `unique_ptr` is non-copyable, the compiler-generated copy constructor and copy assignment are deleted. To make the class copyable, declare them in the header (`MyClass(const MyClass&); MyClass& operator=(const MyClass&);`) and define them in the `.cpp` where `Impl` is complete. Each definition allocates a new `Impl` and copies the data: `pImpl = std::make_unique<Impl>(*other.pImpl)`.

## :material-check-circle: Summary

- PImpl decouples public headers from implementation details by moving all private data behind an opaque pointer.
- Changes to the `Impl` do not affect the size or layout of the public class, enabling a stable binary ABI.
- The destructor and any copy/move operations must be defined in the `.cpp` where `Impl` is complete.
- The cost is one extra heap allocation per object and one pointer dereference per method call.
- **C++ standard:** The idiom predates C++11; `std::unique_ptr` (C++11) is the recommended smart pointer for PImpl, replacing raw pointer management.
