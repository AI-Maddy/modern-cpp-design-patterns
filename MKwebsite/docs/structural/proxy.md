# :material-shield-account: Proxy

<div class="grid cards" markdown>
- :material-lightbulb-on: **Intuition** — Place a stand-in in front of a real object to control, delay, or enrich access to it
- :material-vector-polyline: **Structure** — Proxy and RealSubject share the Subject interface; Proxy holds a reference to RealSubject and intercepts calls
- :material-alert: **Pitfall** — A Proxy that adds significant latency or silently drops calls breaks the principle of least surprise — document all interceptions clearly
- :material-check-circle: **Use When** — You need lazy initialization, access control, logging, caching, or remote access without changing the real object's interface
</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    The Proxy pattern inserts a surrogate object in front of a real object. Both the proxy and the real object implement the same interface, so clients cannot tell the difference — unless the proxy intentionally changes the observable behavior by adding access checks, deferring work, logging calls, or forwarding to a remote location.

!!! success "Real-World Analogy"
    A bank's ATM is a proxy for the real bank vault. You interact with the ATM (the proxy) to deposit or withdraw money; the ATM checks your PIN (access control), logs the transaction (audit), and only then instructs the vault (real subject) to release funds. You never touch the vault directly, and the ATM enforces rules the vault itself does not know about.

## :material-vector-polyline: Structure

```mermaid
classDiagram
    class Subject {
        <<interface>>
        +request()
    }
    class RealSubject {
        +request()
    }
    class Proxy {
        -realSubject: RealSubject
        +request()
    }
    class Client {
        +doWork()
    }

    Subject <|.. RealSubject
    Subject <|.. Proxy
    Proxy --> RealSubject : delegates to
    Client --> Subject : uses
```

## :material-book-open-variant: Pattern Analysis

### What This Pattern Does
The Proxy pattern here uses `Engine::apply` as a controlled-access intermediary over the underlying `std::variant<Ready, Busy>` state machine. The proxy evaluates each incoming string command and either grants access (incrementing `handled` when in `Busy{}`) or blocks it (ignoring `"work"` in `Ready{}`, rejecting unrecognized commands). The proxy also controls lifecycle transitions: `"start"` opens access to the underlying resource and `"stop"` revokes it, meaning clients never interact with the `Ready`/`Busy` variant directly.

### What to Test & How
- Verify the proxy grants work-counting access after `"start"`: `handled` increments on subsequent `"work"` calls.
- Verify the proxy blocks premature `"work"` requests in `Ready{}` state — `handled` stays at `0`.
- Verify `"start"` opens the proxy access gate (`mode` becomes `Busy{}`).
- Verify `"stop"` closes the proxy access gate (`mode` returns to `Ready{}`), and subsequent `"work"` calls are blocked again.
- Verify unrecognized commands are rejected by the proxy with no state change.
- Verify the proxy does not allow double-access grant from repeated `"start"` calls.
- Verify multi-cycle proxy open/close accumulation.
- Testing approach: in-process `Engine` construction with direct `apply` calls; assert `engine.handled` and `std::holds_alternative<T>(engine.mode)` after each step; stdout capture for `[PROXY_PATTERN] handled=2`.

### How the Test Cases Were Developed
TC-01 maps the canonical four-command sequence through the proxy to verify correct end-to-end access control. TC-02 specifically tests the proxy's blocking behavior — `"work"` before `"start"` must be denied — which is the defining Proxy characteristic. TC-03 verifies that the `"start"` command opens the proxy gate. TC-04 verifies that `"stop"` closes it and that subsequent `"work"` calls are once again blocked. TC-05 tests the proxy's rejection of unknown commands. TC-06 validates multi-cycle accumulation to confirm the proxy's access gate can be re-opened after closing without corrupting the accumulated work count.

## :material-code-tags: Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Proxy Pattern baseline sample.
     */

    #include <array>
    #include <iostream>
    #include <string_view>
    #include <variant>

    namespace proxy_pattern {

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

    }  // namespace proxy_pattern

    int main() {
        using namespace proxy_pattern;

        Engine engine;
        constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
        for (const auto op : kOps) {
            engine.apply(op);
        }

        std::cout << "[PROXY_PATTERN] handled=" << engine.handled << "\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Proxy Pattern example: Scenario 1.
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

        std::cout << "Proxy Pattern | Scenario 1 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Proxy Pattern example: Scenario 2.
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

        std::cout << "Proxy Pattern | Scenario 2 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 3"
    ```cpp
    /**
     * Proxy Pattern example: Scenario 3.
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

        std::cout << "Proxy Pattern | Scenario 3 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 4"
    ```cpp
    /**
     * Proxy Pattern example: Scenario 4.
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

        std::cout << "Proxy Pattern | Scenario 4 | total=" << total << "\n";
        return 0;
    }
    ```

=== "Example 5"
    ```cpp
    /**
     * Proxy Pattern example: Scenario 5.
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

        std::cout << "Proxy Pattern | Scenario 5 | total=" << total << "\n";
        return 0;
    }
    ```

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **Silent rejection without notification:** A proxy that quietly drops requests (like ignoring `"work"` in `Ready{}`) can make debugging very hard. Consider logging or at least counting rejected calls in production code.
    - **Lazy proxy initialization race conditions:** In multithreaded code, a lazy-initialization proxy (virtual proxy) that creates the real object on first use must synchronize the check-then-create sequence, or two threads may create the real object simultaneously.
    - **Proxy diverging from RealSubject interface:** If the proxy adds methods not in the Subject interface, clients start depending on the proxy type directly — this breaks the transparent substitution the pattern is supposed to provide.

!!! danger "Anti-Pattern"
    Using a Proxy to add business logic (pricing rules, discount calculations, workflow decisions) to what should be a pure infrastructure concern (access control, lazy loading, caching). Business logic belongs in the domain model, not in a structural shim. A Proxy that makes business decisions is a God Object in disguise.

## :material-flask: Test Plan

## Overview
Demonstrates the Proxy Pattern using an `Engine` struct that acts as a controlled-access proxy over an internal `std::variant`-based mode state machine (`Ready`/`Busy`). The proxy gates work-counting behind the `Busy` state, allowing access to the `handled` counter only when the underlying resource is in the correct state.

## Unit Under Test
- **File:** `proxy-pattern.cpp`
- **Pattern:** Proxy
- **Key Types/Functions:** `Engine`, `Mode`, `Ready`, `Busy`, `Engine::apply`

## Test Cases

### TC-01: Normal access — start, work twice, stop produces handled=2
- **Given:** A default-constructed `Engine` with `mode=Ready{}` and `handled=0`
- **When:** `apply("start")`, `apply("work")`, `apply("work")`, `apply("stop")` are called
- **Then:** `engine.handled` equals `2` and `engine.mode` holds `Ready{}`

### TC-02: Proxy blocks work when resource is not ready (Ready state)
- **Given:** `Engine` in `Ready{}` (proxy denies work access)
- **When:** `apply("work")` is called without prior `apply("start")`
- **Then:** `engine.handled` remains `0`; the proxy rejects the premature access

### TC-03: Proxy grants access after "start" transitions to Busy
- **Given:** A default-constructed `Engine`
- **When:** `apply("start")` is called
- **Then:** `std::holds_alternative<Busy>(engine.mode)` is `true`; subsequent `"work"` calls are counted

### TC-04: Proxy revokes access after "stop" transitions to Ready
- **Given:** `Engine` in `Busy{}` state
- **When:** `apply("stop")` is called
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is `true`; subsequent `"work"` calls are blocked

### TC-05: Unrecognized command is rejected by proxy with no state change
- **Given:** `Engine` in any state
- **When:** `apply("proxy")` or `apply("")` is called
- **Then:** `mode` and `handled` remain unchanged

### TC-06: Multiple proxy open/close cycles accumulate access count correctly
- **Given:** A default-constructed `Engine`
- **When:** Sequence `"start","work","stop","start","work","work","stop"` is applied
- **Then:** `engine.handled` equals `3`

## Edge Cases
- An empty `string_view` does not match any proxy command and is silently rejected.
- Mixed-case commands like `"Stop"` are not recognized by the proxy.
- Calling `apply("start")` twice does not double the proxy's access grant.
- The proxy does not expose `mode` directly; only `apply` and `handled` are the observable interface.

## Expected Outputs / Assertions
- Stdout line: `[PROXY_PATTERN] handled=2`
- `engine.handled == 2` after canonical sequence `{"start","work","work","stop"}`
- `std::holds_alternative<Busy>(engine.mode) == true` after `"start"`
- `std::holds_alternative<Ready>(engine.mode) == true` after `"stop"`
- `engine.handled == 0` when `"work"` is applied before `"start"`

## :material-help-circle: Flashcards

???+ question "What is the Proxy pattern?"
    Proxy provides a surrogate or placeholder for another object and controls access to it. The proxy and the real object share the same interface, so the client cannot tell which one it is talking to. The proxy may add access control, lazy initialization, logging, caching, or remote forwarding transparently.

???+ question "When should you use Proxy?"
    Use Proxy when you need controlled access to a real object without changing the object's interface. Common use cases: virtual proxy (defer expensive object creation until first use), protection proxy (check permissions before forwarding), caching proxy (return cached result when available), and remote proxy (marshal calls across a network).

???+ question "What are the key participants in Proxy?"
    - **Subject:** The common interface that both the Proxy and the RealSubject implement.
    - **RealSubject:** The real object the proxy represents. Does the actual work.
    - **Proxy:** Holds a reference to RealSubject, implements Subject, and intercepts calls to add pre/post-processing.
    - **Client:** Operates on the Subject interface without knowing whether it has a Proxy or RealSubject.

???+ question "How does Proxy differ from Decorator?"
    Both wrap an object with the same interface, but their intent differs. A Proxy controls access to the wrapped object — it decides whether to forward a call at all and may do so lazily. A Decorator always forwards every call and adds behavior around it. Proxy is about control; Decorator is about enrichment.

## :material-clipboard-check: Self Test

=== "Question 1"
    What problem does the Proxy pattern solve?

=== "Answer 1"
    Proxy solves the problem of needing to control, defer, or enrich access to an object without modifying the object itself or changing the interface clients use to access it. It inserts a transparent intermediary that can gate, log, cache, or forward operations, keeping the client and the real object decoupled from these cross-cutting concerns.

=== "Question 2"
    Name a real-world example of Proxy in the C++ standard library or embedded systems.

=== "Answer 2"
    `std::shared_ptr` and `std::unique_ptr` are smart pointer proxies — they implement pointer semantics (`operator*`, `operator->`) while adding automatic resource management (reference counting or unique ownership). In embedded systems, a memory-mapped register accessor class that validates address bounds and logs writes before forwarding them to the hardware register acts as a Protection/Logging Proxy over raw memory access.

## :material-check-circle: Summary

- Proxy interposes a stand-in that shares the real object's interface, making substitution transparent to clients.
- There are four common proxy types: Virtual (deferred creation), Protection (access control), Caching (return memoized results), and Remote (forward across processes or networks).
- The proxy should be as thin as possible — it must not become a second implementation of the real object's logic.
- Thread safety is a critical concern for lazy proxies: use `std::once_flag` and `std::call_once` for thread-safe lazy initialization in C++.
- **C++ tip:** Operator overloading (`operator->`, `operator*`, `operator()`) lets C++ proxies feel syntactically identical to the objects they wrap — `std::shared_ptr` exploits this, and custom smart handles for file descriptors or GPU resources can too.
