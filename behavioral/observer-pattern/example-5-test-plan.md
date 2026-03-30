# Test Plan: example-5

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 5 file is the final Observer pattern demonstration, confirming that the observer (lambda) with an empty capture list `[]` maintains no state between event notifications — it is a truly stateless observer that reacts to each `Step` event independently, making the accumulated total purely a function of the event sequence and the initial accumulator.

### What to Test & How
- Verify the stateless observer accumulates `{1, 1, 2, 1}` to total=5 — accumulate result comparison.
- Verify the Scenario 5 label appears in stdout — exact string check.
- Verify the observer is the final scenario — Scenario 5 is the last in the series.
- Verify stdout contains "Observer Pattern | Scenario 5 | total=5" — stdout capture.
- Verify `main()` returns 0 indicating successful observation and reporting.
- Verify changing the initial accumulator to 1 shifts the observer's final total to 6 — confirming the initial value is part of the observation baseline.

### How the Test Cases Were Developed
TC-01 is the canonical stateless-observer result. TC-02 checks the Scenario 5 label as the series terminus. TC-03 verifies Scenario 5 is the last case, confirming the complete series covers five distinct scenarios. TC-04 validates the full output line. TC-05 checks the exit code as a sanity check for the complete observation-and-reporting cycle. TC-06 shifts the initial accumulator from 0 to 1 to give total=6, which demonstrates the observer's total is sensitive to the initial state and that the accumulator is not hard-coded to 5.

## Overview
Demonstrates Scenario 5 of the Observer pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-5.cpp`
- **Pattern:** Observer
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value 0
- **Then:** The computed total equals 5

### TC-02: Output label is "Scenario 5"
- **Given:** The program runs
- **When:** stdout is captured
- **Then:** The line contains "Scenario 5"

### TC-03: Scenario 5 is the last example file for the observer pattern
- **Given:** Five example files exist
- **When:** They are listed alphabetically
- **Then:** example-5 is last and its label reflects "Scenario 5"

### TC-04: Printed output contains the Scenario 5 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Observer Pattern | Scenario 5 | total=5`

### TC-05: main() returns 0 indicating success
- **Given:** The program executes normally
- **When:** The process exits
- **Then:** The exit code is 0

### TC-06: Changing the initial accumulator to 1 shifts total to 6
- **Given:** The same flow array but `std::accumulate(flow.begin(), flow.end(), 1, lambda)`
- **When:** Accumulate runs
- **Then:** Result is 6, confirming the initial value adds to the sum

## Edge Cases
- A flow of one step with cost=0 gives total=0
- A flow of two steps each with cost=2 and one with cost=1 also gives total=5
- Costs that alternate between positive and negative produce a total that is the algebraic sum

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Observer Pattern | Scenario 5 | total=5\n`
- Program exits with return code 0
