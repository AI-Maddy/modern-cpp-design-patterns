# Test Plan: example-3

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 3 file demonstrates the Visitor pattern with a focus on complete traversal: the visitor (lambda) is applied to every element in the `Step` array structure, and no element is excluded from visitation — `std::accumulate(flow.begin(), flow.end(), ...)` guarantees full traversal of the structure, which is a key correctness requirement of the Visitor pattern.

### What to Test & How
- Verify complete-traversal visitation of all four Steps `{1, 1, 2, 1}` produces total=5 — accumulate result comparison.
- Verify the Scenario 3 label appears in stdout — exact string check.
- Verify all four Steps are visited — the full `[begin, end)` range is traversed, none skipped.
- Verify stdout contains "Visitor Pattern | Scenario 3 | total=5" — stdout capture.
- Verify the visitor accumulates partial totals correctly — after visiting costs 1, 1, 2, 1 the running totals are 1, 2, 4, 5.
- Verify cross-scenario consistency — all five Visitor examples produce total=5.

### How the Test Cases Were Developed
TC-01 is the canonical complete-traversal result. TC-02 checks the Scenario 3 label. TC-03 confirms that all four elements are visited with none skipped — an off-by-one error in the range would leave one element unvisited and produce total=4 or less. TC-04 validates the full output format. TC-05 traces the partial running totals (1, 2, 4, 5) to confirm the visitor processes each element in sequence with the correct accumulated state. TC-06 confirms cross-scenario consistency for the five-scenario Visitor series.

## Overview
Demonstrates Scenario 3 of the Visitor pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-3.cpp`
- **Pattern:** Visitor
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value 0
- **Then:** The computed total equals 5

### TC-02: Output label is "Scenario 3"
- **Given:** The program runs
- **When:** stdout is captured
- **Then:** The line contains "Scenario 3"

### TC-03: The visitor traverses each element of the structure (the array)
- **Given:** A four-element array of Steps
- **When:** `std::accumulate` drives the visitation from begin to end
- **Then:** All four Steps are visited; none are skipped

### TC-04: Printed output contains the Scenario 3 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Visitor Pattern | Scenario 3 | total=5`

### TC-05: The cost-visiting lambda accumulates partial results correctly
- **Given:** Steps visited in order: cost=1, cost=1, cost=2, cost=1
- **When:** The visitor accumulates
- **Then:** Partial totals are 1, 2, 4, 5 respectively

### TC-06: Scenario 3 result matches all other scenario results numerically
- **Given:** All five visitor example files use the same flow data and visitor
- **When:** Each is run
- **Then:** All print `total=5`

## Edge Cases
- Visiting a range of zero elements produces the initial accumulator value
- An array containing Steps with all negative costs produces a negative total
- The visitor does not require Steps to have any specific base class or interface

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Visitor Pattern | Scenario 3 | total=5\n`
- Program exits with return code 0
