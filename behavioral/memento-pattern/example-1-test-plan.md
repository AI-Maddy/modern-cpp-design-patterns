# Test Plan: example-1

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 1 file demonstrates the Memento pattern in a cost-snapshot context: the `constexpr std::array<Step, 4>` holds a snapshot of four historical cost states, and `std::accumulate` with the lambda is the restoration mechanism that replays these snapshots, accumulating each saved cost to reconstruct the total without altering the saved state.

### What to Test & How
- Verify the cost-snapshot replay of `{1, 1, 2, 1}` produces total=5 — accumulate result comparison.
- Verify the lambda correctly applies one snapshot at each step — unit test: running_sum=1, Step{1} → result=2.
- Verify all four snapshots are replayed — confirm the lambda is called exactly 4 times.
- Verify stdout contains "Memento Pattern | Scenario 1 | total=5" — stdout capture.
- Verify the `const int total` variable captures the replayed result immutably.
- Verify changing the initial accumulator to 5 shifts the result to 10, confirming the initial is added to replayed costs.

### How the Test Cases Were Developed
TC-01 is the canonical snapshot-replay result from the `flow` data. TC-02 isolates a single snapshot replay step to verify the lambda logic independently. TC-03 confirms all four snapshots are visited by the replay mechanism. TC-04 checks the Scenario 1 label. TC-05 tests the `const` binding of the result, which mirrors the Memento pattern's guarantee that a saved state is not modified when it is restored. TC-06 changes the initial accumulator to verify that it adds to the replayed costs, not replaces them.

## Overview
Demonstrates Scenario 1 of the Memento pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Memento
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value 0
- **Then:** The computed total equals 5

### TC-02: Lambda correctly adds each step cost to the running total
- **Given:** A running sum of 1 and `Step{1}`
- **When:** Lambda is applied
- **Then:** Returns 2

### TC-03: All four steps are visited during accumulation
- **Given:** A four-element array
- **When:** `std::accumulate` runs from begin to end
- **Then:** The lambda is called exactly 4 times

### TC-04: Printed output contains the Scenario 1 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Memento Pattern | Scenario 1 | total=5`

### TC-05: The result variable `total` is const and cannot be changed
- **Given:** `const int total = ...`
- **When:** Any assignment to `total` is attempted
- **Then:** This would be a compile-time error; the value remains 5 throughout `main()`

### TC-06: Using a different initial accumulator value shifts the result
- **Given:** Same array with initial=5
- **When:** Accumulate runs
- **Then:** Result is 10, confirming the initial value is added to the sum

## Edge Cases
- Zero-cost steps contribute nothing to the total
- Negative-cost steps can make the total decrease
- A one-element array with cost=5 gives total=5

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Memento Pattern | Scenario 1 | total=5\n`
- Program exits with return code 0
