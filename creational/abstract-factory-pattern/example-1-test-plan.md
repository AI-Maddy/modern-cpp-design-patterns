# Test Plan: example-1.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example illustrates the Abstract Factory concept by treating each `Step` struct as a discrete product created from a common factory template — all steps share the same `cost`-bearing structure and are constructed uniformly via brace initialisation. A `constexpr` array of four `Step` values acts as the product family, and `std::accumulate` with a summing lambda plays the role of the client that consumes those products and derives an aggregate result.

### What to Test & How
- Accumulation correctness: pass the exact `{1, 1, 2, 1}` array and initial value `0` to `std::accumulate` and assert the returned total equals `5`.
- Lambda unit behaviour: invoke the lambda directly with a known partial sum and a single `Step` and assert the return value is their sum.
- Zero-cost neutrality: replace all steps with `Step{0}` and confirm the total is `0` — verifying the lambda does not add hidden bias.
- Commutativity: reorder the costs to `{2, 1, 1, 1}` and confirm the total is still `5`.
- Output format: capture stdout and assert the exact string `Abstract Factory Pattern | Scenario 1 | total=5`.
- Single-element boundary: run `std::accumulate` over a one-element array and assert the result equals that element's cost.

### How the Test Cases Were Developed
TC-01 and TC-02 were derived directly from the `main` function — one verifying the numeric result and one verifying the formatted output, each being a distinct assertion target. TC-03 was added to unit-test the lambda in isolation, decoupling it from the array length so that a lambda bug is not masked by a compensating accumulation bug. TC-04 targets the zero-cost edge, which is the additive identity and must return exactly `0`. TC-05 tests commutativity to confirm the order of steps does not affect correctness. TC-06 covers the boundary where `std::accumulate` operates on a single element, the minimal non-trivial range.

## Overview
Demonstrates the Abstract Factory pattern (Scenario 1) by accumulating the integer `cost` fields of a fixed four-element array of `Step` structs and printing the resulting total. The code exercises `std::accumulate` over a `constexpr` array to produce a single aggregate value.

## Unit Under Test
- **File:** `example-1.cpp`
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
- **Then:** Stdout is `Abstract Factory Pattern | Scenario 1 | total=5`

### TC-03: Lambda correctly forwards individual Step cost
- **Given:** A single `Step{cost=3}` passed to the lambda with accumulator value `0`
- **When:** The lambda `[](int sum, const Step& s){ return sum + s.cost; }` is evaluated
- **Then:** The return value is `3`

### TC-04: Zero-cost steps do not change the accumulation total
- **Given:** An array of four `Step` values each with `cost = 0`
- **When:** `std::accumulate` runs over the array
- **Then:** The total is `0`

### TC-05: Accumulation is associative — order of positive costs sums to same total
- **Given:** The same costs `{1, 1, 2, 1}` reordered as `{2, 1, 1, 1}`
- **When:** `std::accumulate` runs
- **Then:** The total is still `5`

### TC-06: Single-element flow produces correct total
- **Given:** An array of one `Step{cost=7}`
- **When:** `std::accumulate` is called with initial value `0`
- **Then:** Total equals `7`

## Edge Cases
- All `Step` costs are zero — total must be `0`
- Negative cost values (e.g., `Step{-1}`) — accumulation should produce the correct algebraic sum
- Array with a single element — boundary condition for `std::accumulate`
- Very large cost values approaching `INT_MAX` — potential integer overflow consideration
- Initial accumulator value other than `0` — total should equal that seed plus sum of costs

## Expected Outputs / Assertions
- Program exits with return code `0`
- Stdout contains exactly: `Abstract Factory Pattern | Scenario 1 | total=5`
- `total` variable evaluates to `5` for the given input array
