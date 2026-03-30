# Test Plan: resource-acquisition-is-initialization-idiom

## Pattern Analysis & Test Strategy

### What This Pattern Does
The RAII idiom ties resource acquisition to object construction and resource release to object destruction, ensuring resources are never leaked even in the presence of exceptions. In this file, `Engine::apply` demonstrates the acquire/release lifecycle: `"start"` acquires the `Busy{}` resource (transitions the `std::variant<Ready, Busy>` mode), `"stop"` releases it back to `Ready{}`, and `"work"` is only processed while the resource is held — mirroring the RAII invariant that guarded operations are only valid between acquisition and release.

### What to Test & How
- Verify `"start"` acquires `Busy{}` state: `std::holds_alternative<Busy>(engine.mode) == true` (in-process state inspection).
- Verify `"stop"` releases back to `Ready{}` state: `std::holds_alternative<Ready>(engine.mode) == true` (in-process state inspection).
- Verify `"work"` increments `engine.handled` only when the resource is held (`Busy` state) — the RAII guard condition.
- Capture stdout and assert the exact string `[RESOURCE_ACQUISITION_IS_INITIALIZATION_IDIOM] handled=2` after the canonical four-operation sequence.
- Test N-time `"work"` accumulation: applying `"work"` N times while `Busy` produces `handled == N` (linear accumulation check).
- Test that unknown commands leave both state and counter unchanged (negative-path test).

### How the Test Cases Were Developed
TC-01 maps to the canonical execution path in `main`. TC-02 and TC-06 directly test the RAII guard: `"work"` before acquisition (TC-02) and `"work"` in bulk (TC-06) verify that the `holds_alternative<Busy>` check acts as the RAII resource-held guard. TC-03 and TC-04 verify the acquire and release transitions independently. TC-05 tests the unknown-command fallthrough.

## Overview
Demonstrates the RAII (Resource Acquisition Is Initialization) idiom using an `Engine` state machine that transitions between `Ready` and `Busy` modes via string commands, counting `"work"` operations that arrive while the engine is in the `Busy` state.

## Unit Under Test
- **File:** `resource-acquisition-is-initialization-idiom.cpp`
- **Pattern:** Resource Acquisition Is Initialization (RAII) Idiom
- **Key Types/Functions:** `Engine`, `Engine::apply`, `Ready`, `Busy`, `Mode`

## Test Cases

### TC-01: Canonical sequence yields handled=2
- **Given:** Default `Engine` (`mode=Ready{}`, `handled=0`)
- **When:** `{"start", "work", "work", "stop"}` applied
- **Then:** `engine.handled == 2`; stdout is `[RESOURCE_ACQUISITION_IS_INITIALIZATION_IDIOM] handled=2`

### TC-02: "work" while in Ready state is not counted
- **Given:** `Engine` with mode `Ready{}`
- **When:** `"work"` applied
- **Then:** `engine.handled == 0`

### TC-03: "start" acquires Busy state (analogous to resource acquisition)
- **Given:** Engine in `Ready`
- **When:** `"start"` applied
- **Then:** `std::holds_alternative<Busy>(engine.mode)` is `true`

### TC-04: "stop" releases Busy state (analogous to resource release)
- **Given:** Engine in `Busy`
- **When:** `"stop"` applied
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is `true`

### TC-05: Unrecognised operation leaves engine unchanged
- **Given:** Engine in `Busy` state, `handled=2`
- **When:** `"acquire"` (unknown) applied
- **Then:** State and counter unchanged

### TC-06: "work" counted per call — not in bulk
- **Given:** Engine in `Busy` state
- **When:** `"work"` applied `N` times
- **Then:** `engine.handled == N`

## Edge Cases
- `"start"` while already in `Busy`: re-acquires `Busy{}` with no additional effect
- `"stop"` while in `Ready`: re-assigns `Ready{}` with no effect on `handled`
- Empty string op: all branches bypassed; state unchanged
- Long alternating sequences: `handled` accumulates only during `Busy` windows

## Expected Outputs / Assertions
- stdout: `[RESOURCE_ACQUISITION_IS_INITIALIZATION_IDIOM] handled=2`
- `engine.handled == 2` after canonical four-op sequence
- `engine.handled == 0` for no `"work"` op
- Default `engine.mode` holds `Ready{}`
- After `"start"` mode holds `Busy{}`; after `"stop"` mode holds `Ready{}`
