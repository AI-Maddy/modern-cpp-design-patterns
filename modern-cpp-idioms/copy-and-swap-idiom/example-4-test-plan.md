# Test Plan: example-4

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 4 of the Copy-and-Swap idiom context with the same `Step`-accumulation pipeline: a `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}` is reduced by a stateless lambda passed to `std::accumulate`, and the result is written to stdout under a `"Scenario 4"` label. The `Step` struct is a plain aggregate with a single `int cost` field and no user-defined constructors.

### What to Test & How
- Assert `total == 5` for costs `{1, 1, 2, 1}` and initial value `0` (in-process value check).
- Capture stdout and assert the exact line `"Copy And Swap Idiom | Scenario 4 | total=5"` (stdout capture).
- Verify `Step` aggregate construction: `Step{2}.cost == 2` (struct member access check).
- Confirm the lambda's `const Step&` parameter prevents mutation of array elements (compile-level property).
- Test cost-doubling sensitivity: replacing all costs with `{2, 2, 4, 2}` should yield `total == 10`.

### How the Test Cases Were Developed
TC-01 is the canonical execution path. TC-02 tests the output label specific to Scenario 4. TC-03 verifies `Step` aggregate semantics to confirm no constructor side-effects influence the cost values. TC-04 and TC-05 check lambda input-immutability and the additive identity property of the zero initial value. TC-06 introduces a proportional scaling edge case to confirm the linear relationship between cost values and the total.

## Overview
Demonstrates Scenario 4 of the Copy-and-Swap idiom using a cost accumulation pipeline over a fixed array of `Step` objects, printing a labeled total to stdout.

## Unit Under Test
- **File:** `example-4.cpp`
- **Pattern:** Copy and Swap Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Standard accumulation of four steps yields 5
- **Given:** `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** Accumulated from initial value `0`
- **Then:** `total == 5`

### TC-02: Output line matches expected Scenario 4 format
- **Given:** Program completes without error
- **When:** `std::cout` executes
- **Then:** stdout contains `"Copy And Swap Idiom | Scenario 4 | total=5\n"`

### TC-03: `Step` struct is a plain aggregate with a single `int cost` member
- **Given:** `struct Step { int cost; }`
- **When:** Constructed as `Step{2}`
- **Then:** `step.cost == 2`; no constructor side effects

### TC-04: Lambda receives each Step by const reference
- **Given:** Lambda signature `[](int sum, const Step& s)`
- **When:** Called during accumulation
- **Then:** `s` cannot be modified; original array elements are safe from mutation

### TC-05: Initial value of 0 is the identity for addition
- **Given:** Accumulation starts at `0`
- **When:** First step has cost `1`
- **Then:** Partial result after first step is `0 + 1 = 1`

### TC-06: Changing Step costs proportionally changes total
- **Given:** All steps doubled to `{Step{2}, Step{2}, Step{4}, Step{2}}`
- **When:** Accumulated
- **Then:** `total == 10`, exactly double the original `5`

## Edge Cases
- All step costs set to `INT_MAX / 4`: overflow risk during accumulation
- Array size of zero: `std::accumulate` returns `0` (initial value), never dereferences
- Steps with negative costs: accumulator handles subtraction correctly
- Floating-point costs (if `Step::cost` were `float`): precision issues with accumulation order

## Expected Outputs / Assertions
- `total == 5` for `{1, 1, 2, 1}`
- stdout: `"Copy And Swap Idiom | Scenario 4 | total=5\n"`
- `main` returns `0`
- Array `flow` is `constexpr`; it is not modified by `std::accumulate`
