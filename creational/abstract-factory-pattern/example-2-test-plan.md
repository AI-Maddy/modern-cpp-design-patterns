# Test Plan: example-2.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 2 example demonstrates the Abstract Factory concept using the same product family structure as Scenario 1: a `constexpr` array of four `Step` values, each constructed via aggregate brace initialisation, forms the factory's output. The client — `std::accumulate` with an inline lambda — consumes these uniform product objects and computes their combined cost, with the "Scenario 2" label in the output string distinguishing this factory variant from the others in the series.

### What to Test & How
- Accumulation result: assert `std::accumulate` over costs `{1, 1, 2, 1}` with initial `0` returns `5`.
- Label uniqueness: capture stdout and confirm the string contains `Scenario 2` and does not contain `Scenario 1` or `Scenario 3`.
- Lambda with zero-cost step: pass a running sum of `4` and `Step{0}` to the lambda and verify the output is still `4`.
- Sequential partial sums: trace the lambda's intermediate values for `{3, 4}` and confirm they are `3` then `7`.
- Mixed-sign accumulation: provide costs `{3, -1, 2, -1}` and assert the total is `3`.
- `constexpr` member access: assert `flow[2].cost == 2` at compile time to confirm the array is correct without running the program.

### How the Test Cases Were Developed
TC-01 and TC-02 are the baseline regression cases derived from `main` — numeric result and formatted output. TC-03 specifically validates the zero-cost identity case for the lambda, chosen because a misimplemented lambda (`sum * s.cost` instead of `sum + s.cost`) would be caught here. TC-04 traces intermediate partial sums to ensure the lambda is applied iteratively in left-to-right order, which is a property of `std::accumulate`. TC-05 exercises negative costs to check that signed arithmetic works correctly throughout the chain. TC-06 was chosen to validate compile-time correctness of the `constexpr` array's contents without depending on runtime execution.

## Overview
Demonstrates the Abstract Factory pattern (Scenario 2) by accumulating the integer `cost` fields of a fixed four-element array of `Step` structs and printing the resulting total. The logic is structurally identical to Scenario 1 but labelled for Scenario 2.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** Abstract Factory
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Correct total for the default four-step flow
- **Given:** A `constexpr` array of four `Step` values with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with an initial value of `0` and the summing lambda
- **Then:** The returned total equals `5`

### TC-02: Output line matches expected format exactly
- **Given:** The program is executed without modification
- **When:** `main` runs to completion
- **Then:** Stdout is `Abstract Factory Pattern | Scenario 2 | total=5`

### TC-03: Lambda correctly accumulates two consecutive steps
- **Given:** Steps with costs `{3, 4}` and initial sum `0`
- **When:** The lambda is applied sequentially
- **Then:** Intermediate value after step 1 is `3`; final value is `7`

### TC-04: All zero-cost steps yield total of zero
- **Given:** Four `Step` values each with `cost = 0`
- **When:** `std::accumulate` runs over the array
- **Then:** Total equals `0`

### TC-05: Mixed positive and negative costs sum algebraically
- **Given:** Steps with costs `{3, -1, 2, -1}`
- **When:** `std::accumulate` runs
- **Then:** Total equals `3`

### TC-06: Label distinguishes Scenario 2 from other scenarios
- **Given:** Programs for Scenario 1 and Scenario 2 are both executed
- **When:** Their stdout is compared
- **Then:** Scenario 2 output contains `Scenario 2` and Scenario 1 output contains `Scenario 1`; the `total=` suffix is the same value (`5`)

## Edge Cases
- All `Step` costs are zero — total must be `0`
- Single-element array — boundary condition for `std::accumulate`
- Costs that produce a total of `INT_MAX` — integer overflow risk
- Negative cost values — algebraic correctness of accumulation
- Array with a large number of elements — performance and correctness at scale

## Expected Outputs / Assertions
- Program exits with return code `0`
- Stdout contains exactly: `Abstract Factory Pattern | Scenario 2 | total=5`
- `total` evaluates to `5` for the given `{1, 1, 2, 1}` input
