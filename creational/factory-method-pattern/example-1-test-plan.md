# Test Plan: example-1.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 1 example illustrates the Factory Method concept by treating each `Step` struct as a product created by a concrete factory: all four steps are constructed from the same aggregate template but carry individually specified `cost` values. The `std::accumulate` call with a summing lambda acts as the client that invokes the factory's product sequence and reduces the resulting products to a total cost, showing how factory-produced objects are consumed uniformly regardless of individual variation.

### What to Test & How
- Accumulation correctness: accumulate `{1, 1, 2, 1}` from seed `0` and assert total is `5`.
- Lambda unit behaviour: call the lambda directly with running sum `2` and `Step{3}` and assert return value is `5`.
- Index-2 cost inspection: read `flow[2].cost` and assert it is `2`, the only element with a non-unit cost.
- All-zero costs: replace all steps with `Step{0}` and assert the total is `0`.
- Output string: capture stdout and assert it matches exactly `Factory Method Pattern | Scenario 1 | total=5`.
- Exit code: assert the process exits with code `0`.

### How the Test Cases Were Developed
TC-01 and TC-02 are lifted directly from the `main` function — the numeric total and its printed representation — and form the minimum correctness check. TC-03 unit-tests the lambda independently of the array so that a summation bug is caught without needing the full four-step context. TC-04 isolates the index-2 element, which is the unique high-cost step and therefore the most likely to be initialised incorrectly. TC-05 tests the zero-cost boundary where the lambda must not add any value, confirming it is a pure addition rather than an offset-biased function. TC-06 verifies clean termination at the process level.

## Overview
Demonstrates the Factory Method pattern (Scenario 1) by summing the `cost` fields of a fixed four-element `Step` array using `std::accumulate` and printing the labeled total. This pattern scenario models the product-creation step sequence typical of Factory Method usage.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Factory Method
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Default input yields total of 5
- **Given:** `constexpr` array `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` is called with initial value `0`
- **Then:** `total` equals `5`

### TC-02: Output line matches expected format
- **Given:** Unmodified program
- **When:** `main` executes
- **Then:** Stdout is `Factory Method Pattern | Scenario 1 | total=5`

### TC-03: Lambda adds each step's cost to running sum
- **Given:** Running sum of `2` and `Step{cost=3}`
- **When:** Lambda `[](int sum, const Step& s){ return sum + s.cost; }` is evaluated
- **Then:** Return value is `5`

### TC-04: Step at index 2 contributes cost of 2 (the highest)
- **Given:** Array `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** Individual element costs are inspected
- **Then:** `flow[2].cost == 2` and all others are `1`

### TC-05: Replacing all costs with 0 yields total of 0
- **Given:** Four `Step{0}` elements
- **When:** Accumulation runs
- **Then:** `total == 0` and program still prints `total=0`

### TC-06: Program terminates with exit code 0
- **Given:** Normal execution of `main`
- **When:** Process exits
- **Then:** Exit code is `0`

## Edge Cases
- All zero-cost steps — total is `0`
- Negative cost in one step — algebraically correct sum
- Single-element array — `std::accumulate` over a range of one
- Very large cost values — potential `int` overflow
- Initial accumulator value non-zero — result is seed plus sum of costs

## Expected Outputs / Assertions
- Program exits with return code `0`
- Stdout contains exactly: `Factory Method Pattern | Scenario 1 | total=5`
- `total` equals `5` for the `{1, 1, 2, 1}` input
