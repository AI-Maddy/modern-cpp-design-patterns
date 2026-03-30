# Test Plan: perfect-forwarding-idiom

## Pattern Analysis & Test Strategy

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
