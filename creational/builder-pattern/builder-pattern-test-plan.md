# Test Plan: builder-pattern.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
The Builder pattern is demonstrated here through an `Engine` struct that uses `std::variant<Ready, Busy>` as its `mode` field, enforcing a strict assembly protocol: the engine must be explicitly `start`-ed before work is counted and `stop`-ped when done — mirroring how a builder assembles a product step-by-step only within a valid construction session. The `Engine::apply` method acts as the director, routing each operation string to the correct state-transition or work-counting logic.

### What to Test & How
- State transition to `Busy`: assert `std::holds_alternative<Busy>(engine.mode)` is true immediately after `apply("start")`.
- State transition to `Ready`: assert `std::holds_alternative<Ready>(engine.mode)` after `apply("stop")`.
- Work counting during `Busy` window: call `apply("work")` twice while `Busy` and assert `handled == 2`.
- Work ignored in `Ready` state: call `apply("work")` without prior `start` and assert `handled == 0`.
- Multi-cycle accumulation: apply `start, work, stop, start, work, work, stop` and assert `handled == 3`.
- Unrecognized operations: pass an unknown string and verify state and `handled` are unchanged.
- Output format: capture stdout and assert the exact string `[BUILDER_PATTERN] handled=2`.

### How the Test Cases Were Developed
TC-01 is the canonical program trace from `main` (`start, work, work, stop`) and validates the primary happy path. TC-02 and TC-03 map to the two branch conditions of `apply` — one for `Busy` entry and one for the guard that silences `work` in `Ready` state. TC-04 and TC-05 cover the symmetric reverse transitions (`Busy→Ready` and multi-window accumulation), which require the variant state to correctly track across calls. TC-06 probes the implicit no-op branch for strings that match none of the three recognised operations.

## Overview
Demonstrates the Builder pattern via an `Engine` struct that transitions between `Ready` and `Busy` states using `std::variant`, counting work items only while the engine is in the `Busy` state. A fixed sequence of operations (`start`, `work`, `work`, `stop`) drives the engine and the total handled count is printed.

## Unit Under Test
- **File:** `builder-pattern.cpp`
- **Pattern:** Builder
- **Key Types/Functions:** `Engine`, `Engine::apply`, `Mode`, `Ready`, `Busy`

## Test Cases

### TC-01: Full happy-path sequence produces correct handled count
- **Given:** A default-constructed `Engine` (mode = `Ready`, handled = 0)
- **When:** `apply` is called with `"start"`, `"work"`, `"work"`, `"stop"` in that order
- **Then:** `engine.handled` equals `2` and stdout contains `[BUILDER_PATTERN] handled=2`

### TC-02: Work is ignored when engine is in Ready state
- **Given:** A default-constructed `Engine` (mode = `Ready`)
- **When:** `apply("work")` is called without a prior `apply("start")`
- **Then:** `engine.handled` remains `0`

### TC-03: Engine transitions to Busy after "start"
- **Given:** A default-constructed `Engine` in `Ready` mode
- **When:** `apply("start")` is called
- **Then:** `std::holds_alternative<Busy>(engine.mode)` returns `true`

### TC-04: Engine transitions back to Ready after "stop"
- **Given:** An `Engine` in `Busy` mode (after `apply("start")`)
- **When:** `apply("stop")` is called
- **Then:** `std::holds_alternative<Ready>(engine.mode)` returns `true`

### TC-05: Multiple cycles accumulate handled count correctly
- **Given:** A default-constructed `Engine`
- **When:** Sequence `start, work, stop, start, work, work, stop` is applied
- **Then:** `engine.handled` equals `3`

### TC-06: Unrecognized operation string leaves state and count unchanged
- **Given:** An `Engine` in `Ready` state with `handled = 0`
- **When:** `apply("idle")` or any string other than `"start"`, `"stop"`, `"work"` is called
- **Then:** Mode remains `Ready` and `handled` remains `0`

## Edge Cases
- Calling `apply("stop")` on an already-`Ready` engine — no crash, state stays `Ready`
- Calling `apply("start")` on an already-`Busy` engine — mode remains `Busy`, no double-count
- Empty string `apply("")` — neither branch fires, state and count unchanged
- Sequence of only `"work"` calls with no `"start"` — `handled` must stay `0`
- Very long alternating `start`/`stop` sequence without `work` — `handled` must remain `0`

## Expected Outputs / Assertions
- Program exits with return code `0`
- Stdout contains exactly: `[BUILDER_PATTERN] handled=2`
- `engine.handled` is `2` after the four-operation sequence in `main`
- `engine.mode` holds `Ready{}` after the final `"stop"` operation
