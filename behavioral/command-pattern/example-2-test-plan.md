# Test Plan: example-2

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 2 file demonstrates the Command pattern through sequential cost-command dispatch: each `Step` is a command with a single `cost` payload, and the stateless lambda acts as the invoker that extracts and applies each command's payload in order without capturing or mutating any external state, making the invoker reusable across repeated calls.

### What to Test & How
- Verify the four-command sequence `{1, 1, 2, 1}` produces total=5 — accumulate result assertion.
- Verify the Scenario 2 label distinguishes this file from Scenario 1 — compare exact stdout strings from both examples.
- Verify the lambda invoker is stateless — calling it with the same arguments twice returns the same value, confirming no mutable closure state.
- Verify stdout contains "Command Pattern | Scenario 2 | total=5" — stdout capture.
- Verify the `constexpr` array is accessible via iterators at runtime — confirm all four `Step` costs are readable through begin/end.
- Verify result invariance under reordering — since addition is commutative, a reordered command sequence gives the same total.

### How the Test Cases Were Developed
TC-01 establishes the primary total from the canonical command array. TC-02 specifically tests the Scenario 2 label to ensure output format uniqueness across the series. TC-03 tests statelessness of the lambda invoker: if it were capturing mutable state, repeated calls with identical arguments could return different values. TC-04 validates the full output line format. TC-05 confirms the iterator-based command dispatch mechanism works at runtime for a constexpr source array. TC-06 uses the commutativity property of integer addition to confirm the invoker is not order-dependent in a way that would break a different valid command ordering.

## Overview
Demonstrates Scenario 2 of the Command pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** Command
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value 0 and the cost-summing lambda
- **Then:** The computed total equals 5

### TC-02: Scenario 2 label is distinct from Scenario 1 in the output
- **Given:** Both example-1 and example-2 run
- **When:** Their stdout lines are compared
- **Then:** They differ only in the scenario number

### TC-03: Lambda is stateless and produces the same result on repeated calls
- **Given:** The same `(sum, step)` arguments
- **When:** The lambda is called twice
- **Then:** Both calls return the same value

### TC-04: Printed output contains the Scenario 2 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Command Pattern | Scenario 2 | total=5`

### TC-05: Constexpr array elements are accessible at runtime via iterator
- **Given:** A constexpr array of Steps
- **When:** The range `[flow.begin(), flow.end())` is traversed
- **Then:** All four `Step` objects are accessible and their costs read correctly

### TC-06: Total is unchanged regardless of evaluation order within accumulate
- **Given:** Addition is commutative
- **When:** The lambda sums costs in any order
- **Then:** The result is always 5 for `{1, 1, 2, 1}`

## Edge Cases
- Using `std::accumulate` with a non-zero initial value shifts the total by that amount
- A flow with a single step of cost 5 produces the same numeric total
- Negative cost values decrease the total below zero

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Command Pattern | Scenario 2 | total=5\n`
- Program exits with return code 0
