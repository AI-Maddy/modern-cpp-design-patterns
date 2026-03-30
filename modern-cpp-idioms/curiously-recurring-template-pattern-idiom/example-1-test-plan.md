# Test Plan: example-1

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 1 of the CRTP idiom context by accumulating `Step::cost` values from a `constexpr std::array<Step, 4>` using `std::accumulate` and a stateless lambda. The `Step` aggregate carries a single `int cost` field; the lambda sums costs into a `const int total` which is printed with a `"Scenario 1"` label, illustrating a zero-overhead, compile-time-known data-reduction pattern.

### What to Test & How
- Assert `total == 5` for `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial value `0` (in-process value check).
- Capture stdout and assert the exact string `"Curiously Recurring Template Pattern Idiom | Scenario 1 | total=5"` (stdout capture).
- Verify the lambda computes `sum + s.cost` correctly with known inputs such as `sum=3, cost=2 → 5` (isolated lambda invocation test).
- Confirm all four array elements contribute: removing or zeroing any element changes the total by that element's cost (element-coverage test).
- Test `const int total` immutability: no reassignment is possible after `std::accumulate` returns (compile-time property).

### How the Test Cases Were Developed
TC-01 is the primary execution path derived from the fixed `constexpr` data. TC-02 validates the exact label format for Scenario 1. TC-03 isolates the lambda's arithmetic correctness independently of the array. TC-04 confirms full range coverage by the `std::accumulate` call. TC-05 and TC-06 probe `const`-correctness and a zero-cost substitution edge case to confirm the sensitivity of individual cost values.

## Overview
Demonstrates Scenario 1 of the CRTP idiom by summing the `cost` fields of four `Step` objects via `std::accumulate` and printing the labeled total.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Curiously Recurring Template Pattern (CRTP) Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Accumulation of {1,1,2,1} yields total of 5
- **Given:** `constexpr std::array<Step, 4> flow{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` runs with initial value `0`
- **Then:** `total == 5`

### TC-02: Output label identifies the CRTP Scenario 1
- **Given:** Program completes without error
- **When:** `std::cout` executes
- **Then:** stdout is `"Curiously Recurring Template Pattern Idiom | Scenario 1 | total=5\n"`

### TC-03: Lambda adds `Step::cost` to running sum
- **Given:** Running sum `3` and `Step{cost=2}`
- **When:** Lambda is invoked
- **Then:** Returns `5`

### TC-04: All four steps are included in accumulation
- **Given:** Four-element array with distinct costs
- **When:** `std::accumulate` iterates over `[begin, end)`
- **Then:** All four costs contribute to the total

### TC-05: `const int total` is immutable after initialisation
- **Given:** `const int total = std::accumulate(...)`
- **When:** Any reassignment is attempted
- **Then:** Compile-time error; value is locked at `5`

### TC-06: Zero-cost step does not change the total
- **Given:** Replace `Step{2}` with `Step{0}`
- **When:** Accumulation runs
- **Then:** `total == 3` (reduced by 2)

## Edge Cases
- Empty array: `std::accumulate` returns initial value `0`
- All costs equal to `1`: total equals array size
- Negative `cost` values: running sum decreases accordingly
- Initial accumulator value `!= 0`: total is offset by that amount

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Curiously Recurring Template Pattern Idiom | Scenario 1 | total=5\n"`
- `main` returns `0`
- `flow` array is unmodified after accumulation (const reference in lambda)
