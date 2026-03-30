# Test Plan: example-1

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 1 of the Expression Template idiom context by accumulating `Step::cost` values from a `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}` using `std::accumulate` and a stateless lambda. The lambda `[](int sum, const Step& s) { return sum + s.cost; }` forms a simple expression that is evaluated by the accumulation fold, producing an immutable `const int total` printed with a `"Scenario 1"` label.

### What to Test & How
- Assert `total == 5` for the canonical `{1, 1, 2, 1}` cost array with initial value `0` (in-process value check).
- Capture stdout and assert the exact string `"Expression Template Idiom | Scenario 1 | total=5"` (stdout capture).
- Verify the lambda's return value for known inputs: `sum=2, cost=3` should return `5` (isolated arithmetic check).
- Confirm all four elements are visited: each element contributes its cost to the sum, so zeroing any element reduces the total by that cost.
- Test `const int total` cannot be reassigned after initialisation (compile-time enforcement property).

### How the Test Cases Were Developed
TC-01 is the primary case from the fixed `constexpr` data. TC-02 validates the `"Scenario 1"` label. TC-03 isolates the lambda's arithmetic by providing deterministic inputs directly. TC-04 tests full range coverage by reasoning about element contributions. TC-05 and TC-06 probe immutability of `total` and a uniform-cost substitution scenario to confirm the accumulation formula responds correctly.

## Overview
Demonstrates Scenario 1 of the Expression Template idiom by accumulating `Step::cost` values from a fixed four-element array and printing the labeled sum.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Expression Template Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Accumulation of {1,1,2,1} produces total=5
- **Given:** `constexpr std::array<Step, 4> flow{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` with initial value `0`
- **Then:** `total == 5`

### TC-02: Correct Scenario 1 label in output
- **Given:** Program runs normally
- **When:** `std::cout` executes
- **Then:** stdout is `"Expression Template Idiom | Scenario 1 | total=5\n"`

### TC-03: Lambda correctly adds cost to running sum
- **Given:** Partial sum `2` and `Step{cost=3}`
- **When:** Lambda invoked
- **Then:** Returns `5`

### TC-04: All four elements are consumed by the accumulation
- **Given:** Four-element array
- **When:** Iterators span `begin()` to `end()`
- **Then:** Every element's cost contributes to total

### TC-05: `const` qualifier on `total` prevents mutation
- **Given:** `const int total = ...`
- **When:** Analysed statically
- **Then:** No further assignment to `total` possible after initialisation

### TC-06: Scenario with all identical costs
- **Given:** All four steps with `cost=1`
- **When:** Accumulated
- **Then:** `total == 4`

## Edge Cases
- Empty range: `std::accumulate` returns `0`
- Negative costs: total can be negative
- Overflow past `INT_MAX`: undefined behaviour
- Re-running the program: deterministic output every time

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Expression Template Idiom | Scenario 1 | total=5\n"`
- `main` returns `0`
