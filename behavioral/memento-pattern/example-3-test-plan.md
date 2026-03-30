# Test Plan: example-3

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 3 file demonstrates the Memento pattern with a focus on the non-mutating property of restoration: `std::accumulate` is a non-mutating algorithm that reads each `Step` memento without modifying it, so the caretaker array `{1, 1, 2, 1}` retains its original state after the restoration completes and can be used again without re-initialisation.

### What to Test & How
- Verify restoring all four mementos produces total=5 — accumulate result comparison.
- Verify the Scenario 3 label appears in stdout — exact string check.
- Verify `std::accumulate` is non-mutating — the source array elements remain `{1, 1, 2, 1}` after accumulation.
- Verify stdout contains "Memento Pattern | Scenario 3 | total=5" — stdout capture.
- Verify the lambda return value propagates correctly as the next accumulator — confirm chain: lambda returns `sum + cost` which becomes the next `sum`.
- Verify doubling all costs doubles the total: `{2, 2, 4, 2}` gives total=10.

### How the Test Cases Were Developed
TC-01 is the primary restoration result. TC-02 checks the Scenario 3 label. TC-03 specifically tests the non-mutating property, which is a key correctness guarantee for the Memento pattern: restoring from a memento must not destroy the saved state. TC-04 validates the full output line. TC-05 traces the lambda's return-value propagation to confirm the restoration accumulates correctly through the chain. TC-06 scales all costs by 2 to verify the restoration result scales linearly — a broken cost field would fail this proportionality check.

## Overview
Demonstrates Scenario 3 of the Memento pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-3.cpp`
- **Pattern:** Memento
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value 0
- **Then:** The computed total equals 5

### TC-02: Scenario label is "Scenario 3"
- **Given:** The program runs
- **When:** stdout is captured
- **Then:** The label in the output line is "Scenario 3"

### TC-03: std::accumulate is a non-mutating algorithm over the range
- **Given:** A constexpr array passed to std::accumulate
- **When:** The algorithm completes
- **Then:** The array elements are unmodified

### TC-04: Printed output contains the Scenario 3 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Memento Pattern | Scenario 3 | total=5`

### TC-05: The lambda returns an int (the sum), which is used as the next accumulator value
- **Given:** Accumulate passes the lambda return value as the next `sum` argument
- **When:** Four iterations run
- **Then:** Final return value of the lambda on the last element is the total (5)

### TC-06: Doubling all costs would double the total
- **Given:** Hypothetical array `{2, 2, 4, 2}` (each cost doubled)
- **When:** Accumulate runs
- **Then:** Total equals 10, twice the canonical total of 5

## Edge Cases
- If the range spans zero elements, accumulate returns the initial value
- Swapping two elements does not change the total (commutativity of addition)
- Adding a fifth element with cost=0 does not change the total

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Memento Pattern | Scenario 3 | total=5\n`
- Program exits with return code 0
