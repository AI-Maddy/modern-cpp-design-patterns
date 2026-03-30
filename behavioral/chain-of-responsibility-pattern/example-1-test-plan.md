# Test Plan: example-1

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates the Chain of Responsibility pattern in a cost-aggregation scenario: each `Step` in the `constexpr std::array<Step, 4>` represents one handler in the chain, and the lambda passed to `std::accumulate` is the responsibility-passing mechanism that sequentially forwards the running total from one Step to the next, adding each handler's `cost` contribution along the way.

### What to Test & How
- Verify that the full four-handler chain `{1, 1, 2, 1}` produces an accumulated total of 5 — direct integer comparison of `std::accumulate` return value.
- Verify the accumulator initial value of 0 does not add an offset — confirm result equals the raw sum of cost fields.
- Verify the lambda correctly extracts `cost` and adds it to the running sum for a single `(sum, Step)` pair — unit-level lambda invocation with known inputs.
- Verify stdout contains the exact pattern label "Chain Of Responsibility Pattern | Scenario 1 | total=5" — subprocess stdout capture.
- Verify all four handlers (steps) are visited — confirm each of the four costs contributes to the final total using incremental-sum reasoning.
- Verify sensitivity to individual handler costs — modifying one step's cost changes the total accordingly.

### How the Test Cases Were Developed
TC-01 is derived from the actual `flow` array data: costs `{1, 1, 2, 1}` sum to 5, making this the primary end-to-end regression. TC-02 isolates the effect of the initial accumulator to rule out any offset bug. TC-03 was developed by extracting one lambda invocation step with a known partial sum (3) and a known cost (2) to verify the binary operation independently. TC-04 targets the stdout output format directly, as this is the only observable side effect from `main()`. TC-05 and TC-06 address boundary reasoning: TC-05 confirms full coverage of all four chain links; TC-06 tests cost-change sensitivity by replacing one link to confirm the chain correctly propagates the changed value.

## Overview
Demonstrates Scenario 1 of the Chain of Responsibility pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Chain of Responsibility
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value 0 and a lambda that sums `cost` fields
- **Then:** The computed total equals 5

### TC-02: Initial accumulator value of 0 does not offset the result
- **Given:** The same four-step flow
- **When:** The accumulator starts at 0 (not any other value)
- **Then:** The result is exactly the sum of the cost fields (5), with no extra offset

### TC-03: Lambda correctly extracts the `cost` field from each `Step`
- **Given:** A `Step` with `cost = 2`
- **When:** The accumulate lambda processes it with a running sum of 3
- **Then:** The lambda returns 5

### TC-04: Printed output contains the correct scenario label and total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Chain Of Responsibility Pattern | Scenario 1 | total=5`

### TC-05: All four steps are visited (none are skipped)
- **Given:** A four-element array iterated from `begin()` to `end()`
- **When:** The accumulate lambda is applied to each element
- **Then:** The lambda is invoked exactly 4 times, touching costs 1, 1, 2, and 1 in order

### TC-06: Changing one step cost changes the total accordingly
- **Given:** An equivalent array where the third step has `cost = 0` instead of 2
- **When:** `std::accumulate` runs
- **Then:** The total equals 3, confirming each step cost directly affects the result

## Edge Cases
- An array of all zero-cost steps should produce total=0
- A single-element array `{Step{7}}` should produce total=7
- Using a non-zero initial accumulator (e.g., 10) shifts the result by that value

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Chain Of Responsibility Pattern | Scenario 1 | total=5\n`
- Program exits with return code 0
