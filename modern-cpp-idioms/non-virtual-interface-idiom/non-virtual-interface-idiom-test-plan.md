# Test Plan: non-virtual-interface-idiom

## Pattern Analysis & Test Strategy

### What This Pattern Does
The Non-Virtual Interface (NVI) idiom separates a public non-virtual interface from private virtual customisation points in a base class, ensuring invariant enforcement before and after each derived-class override call. In this file, `Engine::apply` is the single non-virtual public entry point that dispatches string commands; the `std::variant<Ready, Busy>` mode and the `handled` counter represent the internal state that `apply` manages, enforcing the invariant that `handled` is only incremented when `holds_alternative<Busy>(mode)` is true — analogous to NVI's pre/post-condition enforcement around virtual calls.

### What to Test & How
- Verify `"start"` sets `std::holds_alternative<Busy>(engine.mode)` to `true` (in-process state inspection).
- Verify `"stop"` sets `std::holds_alternative<Ready>(engine.mode)` to `true` (in-process state inspection).
- Verify `"work"` increments `engine.handled` only when mode is `Busy` (guard-condition unit test).
- Capture stdout and assert the exact line `[NON_VIRTUAL_INTERFACE_IDIOM] handled=2` after `{"start","work","work","stop"}`.
- Verify `"work"` after `"stop"` is not counted, confirming the counter invariant is enforced by `apply` regardless of call order.
- Test that unknown commands have no effect on mode or counter (negative-path test).

### How the Test Cases Were Developed
TC-01 maps to the canonical execution path in `main`. TC-02 and TC-06 cover the two sides of the `holds_alternative<Busy>` invariant: `"work"` before `"start"` (invariant blocks increment) and `"work"` immediately after `"stop"` (invariant again blocks increment). TC-03 and TC-04 independently verify the two state transitions. TC-05 tests the unknown-command fallthrough path.

## Overview
Demonstrates the Non-Virtual Interface (NVI) idiom using an `Engine` state machine that transitions between `Ready` and `Busy` variant states in response to string commands, counting `"work"` operations only when in the `Busy` state.

## Unit Under Test
- **File:** `non-virtual-interface-idiom.cpp`
- **Pattern:** Non-Virtual Interface (NVI) Idiom
- **Key Types/Functions:** `Engine`, `Engine::apply`, `Ready`, `Busy`, `Mode`

## Test Cases

### TC-01: Four canonical operations result in handled=2
- **Given:** Default-constructed `Engine` (`mode=Ready{}`, `handled=0`)
- **When:** `{"start", "work", "work", "stop"}` applied via `apply`
- **Then:** `engine.handled == 2`; stdout is `[NON_VIRTUAL_INTERFACE_IDIOM] handled=2`

### TC-02: Counter is not incremented before "start"
- **Given:** `Engine` in `Ready` state
- **When:** `"work"` applied
- **Then:** `engine.handled` stays `0`

### TC-03: "start" sets mode to Busy
- **Given:** `Engine` in `Ready` state
- **When:** `"start"` applied
- **Then:** `std::holds_alternative<Busy>(engine.mode)` is `true`

### TC-04: "stop" resets mode to Ready
- **Given:** `Engine` in `Busy` state
- **When:** `"stop"` applied
- **Then:** `std::holds_alternative<Ready>(engine.mode)` is `true`; `handled` unaffected

### TC-05: Unknown operation causes no state transition
- **Given:** `Engine` in `Busy` state, `handled=3`
- **When:** `"flush"` applied
- **Then:** Mode remains `Busy{}` and `handled` remains `3`

### TC-06: Applying "work" immediately after "stop" does not count
- **Given:** `Engine` after `{"start", "work", "stop"}`
- **When:** Another `"work"` is applied
- **Then:** `engine.handled` is still `1` (only the first `"work"` while Busy counts)

## Edge Cases
- `"stop"` called when already `Ready`: reassigns `Ready{}` with no observable effect
- `"start"` called when already `Busy`: reassigns `Busy{}` with no observable effect
- Empty string operation `""`: no branch matches; state unchanged
- Many sequential `"work"` calls while `Busy`: counter grows linearly

## Expected Outputs / Assertions
- stdout: `[NON_VIRTUAL_INTERFACE_IDIOM] handled=2`
- `engine.handled == 2` after the canonical sequence
- `engine.handled == 0` for no `"work"` while in `Busy` state
- Default `engine.mode` is `Ready{}`
- `engine.mode` is `Busy{}` after `"start"`, `Ready{}` after `"stop"`
