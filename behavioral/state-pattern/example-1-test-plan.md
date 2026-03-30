# Test Plan: example-1

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 1 file demonstrates the State pattern through a cost-accumulation workflow: the `constexpr std::array<Step, 4>` represents a series of states to be visited, and the lambda applied by `std::accumulate` is the state-transition function that aggregates the `cost` field of each visited state, accumulating the total effect of traversing all four states in sequence.

### What to Test & How
- Verify traversing all four cost states `{1, 1, 2, 1}` produces total=5 — accumulate result comparison.
- Verify the lambda correctly aggregates each state's cost contribution — trace running totals 1, 2, 4, 5.
- Verify the `constexpr` array stores four state costs at compile time — confirm element access gives costs 1, 1, 2, 1.
- Verify stdout contains "State Pattern | Scenario 1 | total=5" — stdout capture.
- Verify `std::accumulate` does not alter the source state array — source elements remain unchanged.
- Verify a single-state array `{Step{5}}` produces total=5 — boundary case with one state.

### How the Test Cases Were Developed
TC-01 is the primary four-state traversal result from the `flow` data. TC-02 traces the running total to verify the state-transition function is applied in order and accumulates correctly. TC-03 verifies the compile-time state array to confirm the data is correct before accumulation. TC-04 checks the Scenario 1 label. TC-05 tests non-mutation of the source state array — the State pattern should not destroy states when it visits them. TC-06 uses a single-state boundary case to confirm the accumulation works for minimal input.

## Overview
Demonstrates Scenario 1 of the State pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** State
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value 0
- **Then:** The computed total equals 5

### TC-02: Lambda correctly sums the cost field of each Step
- **Given:** Steps with costs 1, 1, 2, 1 applied sequentially
- **When:** Lambda accumulates each cost onto the running sum
- **Then:** Final sum is 5

### TC-03: The constexpr array stores four Steps at compile time
- **Given:** `constexpr std::array<Step, 4> flow{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** Elements are accessed at runtime
- **Then:** The cost values are 1, 1, 2, 1 respectively

### TC-04: Printed output contains the Scenario 1 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `State Pattern | Scenario 1 | total=5`

### TC-05: std::accumulate does not alter the source array
- **Given:** A constexpr array passed by iterator range
- **When:** Accumulate finishes
- **Then:** The original array values remain 1, 1, 2, 1

### TC-06: A flow with a single step of cost=5 yields the same numeric total
- **Given:** `std::array<Step, 1>{Step{5}}`
- **When:** Accumulate runs
- **Then:** Total equals 5

## Edge Cases
- All-zero costs produce total=0
- One step with a very large cost dominates the total
- Negative costs are valid int values and reduce the running sum

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `State Pattern | Scenario 1 | total=5\n`
- Program exits with return code 0
