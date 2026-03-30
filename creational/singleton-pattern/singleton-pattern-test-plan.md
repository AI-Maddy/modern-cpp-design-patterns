# Test Plan: singleton-pattern.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
The Singleton pattern is modelled here by a single shared `Engine` instance in the `singleton_pattern` namespace: all callers operate on the same object, so any state change made by one caller — switching the `std::variant<Ready, Busy>` mode or incrementing `handled` — is immediately visible to every subsequent caller. The `Engine::apply` method enforces the start/work/stop lifecycle, ensuring that work is counted only within a `Busy` window and that the shared instance's state evolves as a single, coherent sequence.

### What to Test & How
- Single-instance state sharing: invoke `apply("start")` through one reference and `apply("work")` through another reference to the same object; confirm `handled` increments, showing shared state.
- Mode transitions: assert `std::holds_alternative<Busy>` after `apply("start")` and `std::holds_alternative<Ready>` after `apply("stop")`.
- Work guard: call `apply("work")` on the fresh instance before `start` and confirm `handled` stays at 0.
- Full happy-path output: run `start, work, work, stop` and assert `handled == 2` and stdout equals exactly `[SINGLETON_PATTERN] handled=2`.
- Stop-then-work: confirm `apply("work")` after `apply("stop")` does not increment `handled`.
- Unrecognised operations: pass an unknown string and verify state and count are unchanged.

### How the Test Cases Were Developed
TC-01 covers the canonical four-operation sequence from `main` and establishes the primary assertion. TC-02 is the singleton-specific case: it validates the shared-state property by exercising two logical callers on the same instance, which is the defining behaviour of the pattern. TC-03 and TC-04 map directly to the two branch conditions inside `apply` that gate `handled` increments — a work-before-start path and the `"start"` variant-assignment path. TC-05 and TC-06 were chosen to cover the complementary stop-transition and the no-op (unrecognised string) branch, completing the branch coverage of the `apply` method.

## Overview
Demonstrates the Singleton pattern via an `Engine` struct in the `singleton_pattern` namespace that transitions between `Ready` and `Busy` states using `std::variant`, counting work operations only in `Busy` state. The design models a single shared engine instance whose lifecycle is controlled through a strict start/work/stop protocol.

## Unit Under Test
- **File:** `singleton-pattern.cpp`
- **Pattern:** Singleton
- **Key Types/Functions:** `Engine`, `Engine::apply`, `Mode`, `Ready`, `Busy`

## Test Cases

### TC-01: Happy-path sequence produces handled count of 2
- **Given:** A default-constructed `Engine` (mode = `Ready`, handled = 0)
- **When:** `apply("start")`, `apply("work")`, `apply("work")`, `apply("stop")` are called
- **Then:** `engine.handled` equals `2` and stdout contains `[SINGLETON_PATTERN] handled=2`

### TC-02: Single instance — state is shared across all references to the same object
- **Given:** A single `Engine` instance used by all callers (singleton constraint)
- **When:** One caller calls `apply("start")` and a second caller calls `apply("work")`
- **Then:** `handled` increments because both callers operate on the same object state

### TC-03: Work before "start" is silently ignored
- **Given:** Fresh `Engine` in `Ready` state
- **When:** `apply("work")` is called immediately
- **Then:** `handled` remains `0`

### TC-04: "start" sets mode to Busy
- **Given:** `Engine` in `Ready` state
- **When:** `apply("start")` is called
- **Then:** `std::holds_alternative<Busy>(engine.mode)` is `true`

### TC-05: "stop" resets mode to Ready and subsequent work is ignored
- **Given:** `Engine` in `Busy` state
- **When:** `apply("stop")` then `apply("work")` are called
- **Then:** Mode is `Ready` and `handled` does not increment

### TC-06: Unrecognized operation does not alter state or count
- **Given:** `Engine` in any state
- **When:** `apply("destroy")` or any unrecognized string is called
- **Then:** State and `handled` are unchanged

## Edge Cases
- Calling `apply("start")` twice — mode stays `Busy`; no double-entry side effects
- Calling `apply("stop")` on an already-`Ready` engine — no crash, stays `Ready`
- Empty string `apply("")` — no transition, no count change
- Sequence of only `"work"` calls — `handled` must stay `0`
- Sequence of only `"start"` calls — mode becomes `Busy` but `handled` stays `0` since no `"work"` is issued

## Expected Outputs / Assertions
- Program exits with return code `0`
- Stdout contains exactly: `[SINGLETON_PATTERN] handled=2`
- `engine.handled` equals `2` after the four-operation sequence defined in `main`
- `engine.mode` holds `Ready{}` after the final `"stop"` call
