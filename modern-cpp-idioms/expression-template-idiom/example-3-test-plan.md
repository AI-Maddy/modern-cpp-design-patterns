# Test Plan: example-3

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 3 of the Expression Template idiom context by accumulating four `Step::cost` values via `std::accumulate` and printing the total with a `"Scenario 3"` label. The `Step` struct is a trivially copyable aggregate with a single `int cost` member; the lambda `[](int sum, const Step& s) { return sum + s.cost; }` uses built-in `int` addition without any operator overloading, which is the simplest possible "expression" being evaluated in this context.

### What to Test & How
- Assert `total == 5` for `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial value `0` (in-process value check).
- Capture stdout and assert the exact line `"Expression Template Idiom | Scenario 3 | total=5"` (stdout capture).
- Verify `Step` is trivially copyable: `std::is_trivially_copyable<Step>::value == true` (type trait check).
- Confirm `std::accumulate` uses operator+ semantics via the lambda, not any overloaded operator on `Step`.
- Verify the output does not include leading zeros or extra spaces by asserting the exact format of `"5"` in the output.

### How the Test Cases Were Developed
TC-01 is the primary correctness case from fixed data. TC-02 validates the Scenario 3 label. TC-03 and TC-04 focus on the `Step` type properties — trivial copyability and the absence of operator overloading — because these are relevant to the Expression Template context where type representation matters. TC-05 and TC-06 probe output format details and termination conditions.

## Overview
Demonstrates Scenario 3 of the Expression Template idiom using `Step`-based cost accumulation and stdout labeling.

## Unit Under Test
- **File:** `example-3.cpp`
- **Pattern:** Expression Template Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Four-step accumulation equals 5
- **Given:** `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` called
- **Then:** `total == 5`

### TC-02: Scenario 3 label appears in stdout
- **Given:** Successful execution
- **When:** cout statement runs
- **Then:** stdout is `"Expression Template Idiom | Scenario 3 | total=5\n"`

### TC-03: `Step` is a trivially copyable aggregate
- **Given:** `struct Step { int cost; }`
- **When:** `std::is_trivially_copyable<Step>::value` checked
- **Then:** True; safe to copy, move, and pass by value or reference

### TC-04: `std::accumulate` uses operator+ semantics
- **Given:** The lambda returns `sum + s.cost`
- **When:** Compiled
- **Then:** Uses built-in `int` addition; no operator overloading involved

### TC-05: Output does not include leading zeros
- **Given:** `total == 5`
- **When:** Printed via `std::cout`
- **Then:** Output is `"5"`, not `"05"` or `" 5"`

### TC-06: Program terminates normally
- **Given:** All operations complete
- **When:** `return 0` reached
- **Then:** Process exits with code `0`

## Edge Cases
- Very high costs causing total overflow: undefined behaviour
- Zero-length array (hypothetical): returns initial value
- Non-positive costs: total can equal zero or be negative
- Swapped Step order: result unchanged because addition is commutative

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Expression Template Idiom | Scenario 3 | total=5\n"`
- `main` returns `0`
