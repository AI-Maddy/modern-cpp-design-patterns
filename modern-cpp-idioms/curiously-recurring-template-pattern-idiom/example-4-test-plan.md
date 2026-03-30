# Test Plan: example-4

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 4 of the CRTP idiom context using the same `Step`-cost accumulation pattern: a `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}` is folded by a stateless lambda via `std::accumulate`, and the result is output with a `"Scenario 4"` label. The `Step` struct is a single-field aggregate, and `sizeof(Step) == sizeof(int)` because there is no vtable and no padding beyond the `cost` field.

### What to Test & How
- Assert `total == 5` for costs `{1, 1, 2, 1}` with initial accumulator `0` (in-process value check).
- Capture stdout and assert the exact string `"Curiously Recurring Template Pattern Idiom | Scenario 4 | total=5"` (stdout capture).
- Verify `Step{2}.cost == 2` to confirm aggregate initialization sets the field directly (struct member inspection).
- Confirm the initial accumulator value `0` acts as additive identity: changing it to `N` shifts the result to `N + 5`.
- Verify the lambda has no closure state: it can be treated as equivalent to a free function pointer (code-inspection property).

### How the Test Cases Were Developed
TC-01 is the canonical case. TC-02 tests the `"Scenario 4"` label. TC-03 verifies the `sizeof(Step) == sizeof(int)` property to confirm no padding surprises. TC-04 checks that the initial value `0` is the additive identity, ruling out an off-by-N bias. TC-05 and TC-06 probe lambda overhead and the cross-scenario consistency claim (all four scenarios produce `total=5`), providing regression coverage across the scenario family.

## Overview
Demonstrates Scenario 4 of the CRTP idiom with a `Step`-array cost accumulation, printing a scenario-labeled total to stdout.

## Unit Under Test
- **File:** `example-4.cpp`
- **Pattern:** Curiously Recurring Template Pattern (CRTP) Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Four-step accumulation gives total=5
- **Given:** `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` applied with initial value `0`
- **Then:** `total == 5`

### TC-02: Scenario 4 label appears in printed output
- **Given:** Program executes normally
- **When:** cout statement reached
- **Then:** stdout is `"Curiously Recurring Template Pattern Idiom | Scenario 4 | total=5\n"`

### TC-03: `Step` struct holds exactly one field
- **Given:** `struct Step { int cost; }`
- **When:** `sizeof(Step)` is evaluated
- **Then:** `sizeof(Step) == sizeof(int)`; no padding beyond the single member

### TC-04: Initial accumulator value of 0 does not bias result
- **Given:** Accumulation starts at `0`
- **When:** All four steps are processed
- **Then:** Result equals the true sum; an initial value of `N` would yield `N + 5`

### TC-05: Lambda captures nothing and is reusable
- **Given:** The lambda is defined inline without captures
- **When:** Passed to `std::accumulate`
- **Then:** Equivalent to a free function; no closure overhead

### TC-06: Identical code structure across scenarios implies same result
- **Given:** example-4.cpp uses the same cost array as example-1/2/3.cpp
- **When:** All four programs run
- **Then:** All print `total=5`; scenario number in label is the only difference

## Edge Cases
- Very large `cost` values: potential `int` overflow for sums beyond `INT_MAX`
- Negative `cost` values: accumulator decrements; total can be negative
- Mixed types (e.g., `long` costs): would require changing the lambda return type
- Reusing the same lambda object multiple times: stateless, safe to reuse

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Curiously Recurring Template Pattern Idiom | Scenario 4 | total=5\n"`
- `main` returns `0`
