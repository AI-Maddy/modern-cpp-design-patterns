# Test Plan: example-1.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 1 example demonstrates the Builder pattern by modelling an assembly sequence as a `constexpr` array of four `Step` structs, each representing one construction stage with an associated `cost`. The `std::accumulate` call with a summing lambda acts as the director that traverses every `Step` in order and accumulates the total build cost, producing the final assembled product's aggregate metric — a direct analogy to a builder sequentially attaching components to a product under construction.

### What to Test & How
- Total build cost: accumulate `{1, 1, 2, 1}` from seed `0` and assert the result is `5`.
- Lambda correctness: invoke the lambda directly with partial sum `3` and `Step{2}` and assert the return value is `5`.
- Zero-cost step neutrality: apply the lambda with `Step{0}` and confirm the running sum is unchanged.
- All-unit costs: supply four `Step{1}` values and assert the total equals the step count (`4`).
- Output format: assert stdout matches exactly `Builder Pattern | Scenario 1 | total=5`.
- Clean termination: confirm the exit code is `0`.

### How the Test Cases Were Developed
TC-01 is derived directly from the four-step `main` sequence and is the primary correctness assertion. TC-02 verifies the output label so that a copy-paste error (e.g., "Scenario 2" in this file) is caught as a test failure. TC-03 unit-tests the lambda in isolation to decouple accumulation logic from the array definition — a lambda bug would be caught here independently of how many steps are in the array. TC-04 uses `Step{0}` as the additive-identity edge case to confirm the lambda handles zero-cost steps without inflating the total. TC-05 uses all-unit costs as a scaling check — the total must equal the array length, a linear relationship that catches off-by-one loop errors. TC-06 checks clean process termination, which is observable at the integration test level.

## Overview
Demonstrates the Builder pattern (Scenario 1) by summing the `cost` fields of a fixed four-element array of `Step` structs using `std::accumulate` and printing the result. The scenario exercises the aggregate step construction and accumulation idiom commonly used to represent a builder assembly sequence.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Builder
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Correct total for the default four-step flow
- **Given:** A `constexpr` array `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` is called with initial value `0`
- **Then:** Total equals `5`

### TC-02: Output matches expected label and value
- **Given:** The unmodified program
- **When:** `main` executes
- **Then:** Stdout is `Builder Pattern | Scenario 1 | total=5`

### TC-03: Accumulator lambda returns correct partial result
- **Given:** Accumulated sum of `3` and current `Step{cost=2}`
- **When:** The lambda `[](int sum, const Step& s){ return sum + s.cost; }` is evaluated
- **Then:** Return value is `5`

### TC-04: Zero-cost step does not change accumulated total
- **Given:** `Step{cost=0}` added to any running sum
- **When:** The lambda is applied
- **Then:** The sum is unchanged

### TC-05: All steps have cost 1 — total equals step count
- **Given:** Four `Step` values each with `cost=1`
- **When:** `std::accumulate` runs
- **Then:** Total equals `4`

### TC-06: Program terminates cleanly with zero exit code
- **Given:** Normal execution
- **When:** `main` returns
- **Then:** Exit code is `0`

## Edge Cases
- All zero costs — total is `0`
- Single-element array — `std::accumulate` returns the single step's cost
- Negative cost in one step — algebraic sum is computed correctly
- Very large cost values — potential `int` overflow
- Costs summing to exactly `INT_MAX` — boundary of `int` range

## Expected Outputs / Assertions
- Program exits with return code `0`
- Stdout contains exactly: `Builder Pattern | Scenario 1 | total=5`
- `total` equals `5` for the `{1, 1, 2, 1}` cost input
