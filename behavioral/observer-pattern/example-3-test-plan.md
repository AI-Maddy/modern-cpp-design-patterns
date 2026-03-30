# Test Plan: example-3

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 3 file demonstrates the Observer pattern with a focus on const-correct event access: the observer lambda receives each `Step` event via `const Step& s`, ensuring that observing an event does not modify it — the observer is a passive reader of the event's `cost` field, not a mutator, which reflects the Observer pattern's requirement that observers do not alter the subjects they observe.

### What to Test & How
- Verify the const-correct observer accumulates `{1, 1, 2, 1}` to total=5 — accumulate result comparison.
- Verify the Scenario 3 label appears in stdout — exact string check.
- Verify the observer receives each `Step` by `const reference` — the event is not modified during observation.
- Verify stdout contains "Observer Pattern | Scenario 3 | total=5" — stdout capture.
- Verify the cost=2 event contributes 40% of the total (2 out of 5) — relative contribution analysis.
- Verify partial observation: observing only the last three events `{1, 2, 1}` gives sub-total 4.

### How the Test Cases Were Developed
TC-01 is the canonical observer result. TC-02 checks the Scenario 3 label. TC-03 specifically tests const-correct event access, which is a defining property of this scenario — the `const Step& s` parameter ensures the observer reads but does not modify the event. TC-04 validates the output format. TC-05 computes the relative contribution of the cost=2 event as 40% to provide a meaningful analytical assertion beyond just "result equals 5". TC-06 restricts the observation range to the last three events using `begin+1` to confirm partial observation gives the expected sub-total of 4.

## Overview
Demonstrates Scenario 3 of the Observer pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-3.cpp`
- **Pattern:** Observer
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

### TC-03: Lambda receives each Step by const reference, preserving const-correctness
- **Given:** `const Step& s` in the lambda parameter
- **When:** `s.cost` is accessed
- **Then:** The step is not modified; only its cost is read

### TC-04: Printed output contains the Scenario 3 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Observer Pattern | Scenario 3 | total=5`

### TC-05: The third step with cost=2 contributes the most to the total among individual steps
- **Given:** Costs `{1, 1, 2, 1}`
- **When:** Each step's contribution is assessed
- **Then:** The step with cost=2 contributes 40% of the total (2 out of 5)

### TC-06: Accumulating a sub-range of the last 3 steps gives 4
- **Given:** `std::accumulate(flow.begin()+1, flow.end(), 0, lambda)`
- **When:** It runs over `{1, 2, 1}`
- **Then:** Result is 4

## Edge Cases
- Costs equal to zero produce total=0
- A five-element array with costs `{1,1,1,1,1}` gives total=5 (same numeric output)
- Integer type is sufficient for the given test data

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Observer Pattern | Scenario 3 | total=5\n`
- Program exits with return code 0
