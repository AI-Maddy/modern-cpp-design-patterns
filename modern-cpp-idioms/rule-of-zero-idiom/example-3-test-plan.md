# Test Plan: example-3

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 3 of the Rule of Zero idiom context by accumulating `Step::cost` values and printing the result with a `"Scenario 3"` label. The `Step` struct has a trivial move constructor and trivial move assignment — `std::is_trivially_move_constructible<Step>::value == true` and `std::is_trivially_move_assignable<Step>::value == true` — because moving a scalar type is equivalent to copying it. The `std::accumulate` internal accumulator is stack-allocated and auto-destroyed, requiring no user-defined destructor.

### What to Test & How
- Assert `total == 5` for `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial value `0` (in-process value check).
- Capture stdout and assert the exact string `"Rule Of Zero Idiom | Scenario 3 | total=5"` (stdout capture).
- Verify `Step` has a trivial move constructor: `std::is_trivially_move_constructible<Step>::value == true` (type trait check).
- Verify `Step` has a trivial move assignment: `std::is_trivially_move_assignable<Step>::value == true` (type trait check).
- Confirm no memory leaks: no heap allocations occur, so all stack objects are auto-destructed on scope exit.

### How the Test Cases Were Developed
TC-01 is the canonical correctness case. TC-02 validates the Scenario 3 label. TC-03 and TC-04 directly test the Rule-of-Zero trivial-move properties of `Step`, which are the distinguishing type-system checks for this idiom. TC-05 confirms the `std::accumulate` internal accumulator auto-destruction. TC-06 verifies zero memory leaks from no heap allocations.

## Overview
Demonstrates Scenario 3 of the Rule of Zero idiom through the Step-cost accumulation pattern, printing a Scenario-3-labeled total.

## Unit Under Test
- **File:** `example-3.cpp`
- **Pattern:** Rule of Zero Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Sum of costs is 5
- **Given:** `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` applied
- **Then:** `total == 5`

### TC-02: Scenario 3 label in output
- **Given:** Normal execution
- **When:** `std::cout` executes
- **Then:** stdout is `"Rule Of Zero Idiom | Scenario 3 | total=5\n"`

### TC-03: `Step` move constructor is trivial
- **Given:** `struct Step { int cost; }`
- **When:** `std::is_trivially_move_constructible<Step>::value` evaluated
- **Then:** `true`; compiler-generated move is just a copy for scalar types

### TC-04: `Step` move assignment is trivial
- **Given:** Same struct definition
- **When:** `std::is_trivially_move_assignable<Step>::value` evaluated
- **Then:** `true`

### TC-05: `std::accumulate` internal accumulator is a local variable
- **Given:** Standard library implementation
- **When:** `std::accumulate` runs
- **Then:** Accumulator `__init` (or equivalent) is stack-allocated; auto-destroyed on return

### TC-06: Program exit leaves no resources un-freed
- **Given:** No heap allocations
- **When:** Program terminates
- **Then:** No memory leaks; all stack objects destructed automatically

## Edge Cases
- Steps with cost `INT_MIN`: single-element sum is `INT_MIN`; adding another negative overflows
- Constant-folding: compiler may optimise the entire accumulation to a compile-time constant `5`
- Vectorisation: compiler may vectorise the loop; result should be identical
- Debug vs release build: result must be `5` in both configurations

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Rule Of Zero Idiom | Scenario 3 | total=5\n"`
- `main` returns `0`
