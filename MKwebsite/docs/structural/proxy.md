# Proxy

## Pattern Analysis & Test Strategy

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

## Implementation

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

## Test Plan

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
