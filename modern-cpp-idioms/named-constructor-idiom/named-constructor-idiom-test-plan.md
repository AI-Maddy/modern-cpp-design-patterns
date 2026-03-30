# Test Plan: named-constructor-idiom

## Pattern Analysis & Test Strategy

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
