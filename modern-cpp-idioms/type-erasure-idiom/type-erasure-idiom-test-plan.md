# Test Plan: type-erasure-idiom

## Pattern Analysis & Test Strategy

### What This Pattern Does
The Type Erasure idiom hides concrete type information behind a uniform interface, allowing different types to be stored and used polymorphically without inheritance. In this file, `std::variant<Ready, Busy>` — stored in `Engine::mode` — erases the distinction between the two concrete mode types; `Engine::apply` is the uniform interface that dispatches string commands without exposing the internal `Ready`/`Busy` type details to the caller. Assigning `mode = Busy{}` destroys the old `Ready{}` and stores the new type identity in the variant, demonstrating type-erasure-style type management.

### What to Test & How
- Verify `"start"` sets `std::holds_alternative<Busy>(engine.mode)` to `true` (in-process variant inspection).
- Verify `"stop"` sets `std::holds_alternative<Ready>(engine.mode)` to `true` (in-process variant inspection).
- Verify `"work"` increments `engine.handled` only when `holds_alternative<Busy>` is true (guard-condition unit test).
- Capture stdout and assert the exact string `[TYPE_ERASURE_IDIOM] handled=2` after the canonical four-operation sequence.
- Test the variant type-erasure mechanics: assigning `mode = Busy{}` destroys `Ready{}` and stores `Busy{}`.
- Verify unknown commands do not alter state or counter (negative-path test).

### How the Test Cases Were Developed
TC-01 maps to the canonical execution path. TC-02 tests the `holds_alternative<Busy>` guard before `"start"`. TC-03 and TC-04 independently verify the two state transitions. TC-05 tests the unknown-command fallthrough. TC-06 directly exercises the variant type-erasure mechanism by observing that assigning a new alternative destroys the old one — the core type-erasure property being demonstrated.

## Overview
Demonstrates the Type Erasure idiom using an `Engine` state machine that hides `Ready`/`Busy` variant details behind the `Engine::apply` public interface, counting dispatched `"work"` operations only during the `Busy` state.

## Unit Under Test
- **File:** `type-erasure-idiom.cpp`
- **Pattern:** Type Erasure Idiom
- **Key Types/Functions:** `Engine`, `Engine::apply`, `Ready`, `Busy`, `Mode`

## Test Cases

### TC-01: Canonical four-op sequence results in handled=2
- **Given:** Default `Engine` (`mode=Ready{}`, `handled=0`)
- **When:** `{"start", "work", "work", "stop"}` applied in order
- **Then:** `engine.handled == 2`; stdout contains `[TYPE_ERASURE_IDIOM] handled=2`

### TC-02: "work" before "start" is not counted
- **Given:** `Engine` in `Ready` state
- **When:** `"work"` applied
- **Then:** `engine.handled` remains `0`; `holds_alternative<Busy>` is false

### TC-03: "start" sets the mode to Busy
- **Given:** Engine in `Ready`
- **When:** `"start"` applied
- **Then:** `std::holds_alternative<Busy>(engine.mode) == true`

### TC-04: "stop" restores Ready mode
- **Given:** Engine in `Busy`
- **When:** `"stop"` applied
- **Then:** `std::holds_alternative<Ready>(engine.mode) == true`

### TC-05: Unrecognised command leaves state and counter unchanged
- **Given:** Engine in `Busy` state with `handled=1`
- **When:** `"erase"` (unknown op) applied
- **Then:** `engine.mode` remains `Busy{}`; `engine.handled` remains `1`

### TC-06: The variant internally erases the concrete type during assignment
- **Given:** `Mode mode{Ready{}}`
- **When:** `mode = Busy{}` assigned
- **Then:** `mode` now holds a `Busy{}`; the old `Ready{}` is destroyed; type identity is managed by the variant

## Edge Cases
- Assigning `mode = Ready{}` when already holding `Ready{}`: no-op at the value level; assignment semantics invoked
- Very long sequence of `"work"` calls in `Busy`: counter grows linearly; no overflow for reasonable input
- Creating `Engine` on the heap (hypothetical `new Engine`): same behaviour; destructor cleans up correctly
- Using `Engine` in a container like `std::vector<Engine>`: copy semantics work without user-defined special members

## Expected Outputs / Assertions
- stdout: `[TYPE_ERASURE_IDIOM] handled=2`
- `engine.handled == 2` after canonical four-op sequence
- `engine.handled == 0` for `{"work"}` alone
- Default `engine.mode` holds `Ready{}`
- After `"start"` mode holds `Busy{}`; after `"stop"` mode holds `Ready{}`
