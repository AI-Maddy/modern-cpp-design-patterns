# Test Plan: example-2

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 2 file demonstrates the Observer pattern with an emphasis on observer idempotency: the lambda observer always produces the same result for the same `(sum, Step)` notification pair — calling it multiple times with identical arguments returns the same value, meaning the observer's reaction to any given event is deterministic and has no side effects on external state.

### What to Test & How
- Verify the observer accumulates `{1, 1, 2, 1}` to total=5 — accumulate result comparison.
- Verify the Scenario 2 label appears in stdout — exact string check.
- Verify the observer (lambda) is idempotent for identical arguments — calling it twice with the same pair returns the same value.
- Verify stdout contains "Observer Pattern | Scenario 2 | total=5" — stdout capture.
- Verify all four events trigger the observer — `std::accumulate` visits the full iterator range.
- Verify the observer's result with initial=-5 gives total=0 (-5 + 5 = 0), confirming the initial value directly offsets the accumulated total.

### How the Test Cases Were Developed
TC-01 is the full observer-accumulation result. TC-02 checks the Scenario 2 label. TC-03 tests idempotency directly: the Observer pattern requires that an observer's reaction to an event does not have side effects that would alter the result of a repeated reaction to the same event. TC-04 validates the complete output line. TC-05 confirms all four events trigger the observer by verifying the full range `[begin, end)` is traversed. TC-06 sets the initial value to -5 to confirm total=0 after the four events sum to +5, testing the initial-value offset mechanism.

## Overview
Demonstrates Scenario 2 of the Observer pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** Observer
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value 0
- **Then:** The computed total equals 5

### TC-02: Output label is "Scenario 2"
- **Given:** The program runs
- **When:** stdout is captured
- **Then:** The line contains "Scenario 2"

### TC-03: Lambda is idempotent for the same arguments
- **Given:** The same `(sum, step)` pair
- **When:** Lambda is called multiple times
- **Then:** Each call returns the same value; no state is mutated

### TC-04: Printed output contains the Scenario 2 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Observer Pattern | Scenario 2 | total=5`

### TC-05: All four elements of the array are accessed
- **Given:** `std::accumulate(flow.begin(), flow.end(), ...)`
- **When:** The iterator sweeps the full array
- **Then:** Lambda is invoked with each of the four Step objects in sequence

### TC-06: Accumulate with initial value of -5 gives total=0
- **Given:** Same array, but initial=-5
- **When:** Accumulate runs
- **Then:** Result is 0 (−5 + 5 = 0), confirming initial affects result

## Edge Cases
- Very large array sizes still produce correct results because accumulate is O(N)
- Costs of 0 are legal and produce no change in the running total
- Array element order affects nothing when using addition (commutative)

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Observer Pattern | Scenario 2 | total=5\n`
- Program exits with return code 0
