# Test Plan: example-1

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 1 file demonstrates the Observer pattern in a cost-notification context: each `Step` struct is a subject event with a `cost` payload, and the lambda acts as the observer that processes each event sequentially as `std::accumulate` drives the notification cycle — the observer (lambda) is notified of each Step's cost and accumulates its running total in response.

### What to Test & How
- Verify the observer accumulates four events `{1, 1, 2, 1}` to total=5 — accumulate result comparison.
- Verify the observer processes events left-to-right — trace running totals 1, 2, 4, 5.
- Verify the observer can read `s.cost` from any event — unit test: `Step{2}` accessed in lambda gives value 2.
- Verify stdout contains "Observer Pattern | Scenario 1 | total=5" — stdout capture.
- Verify the observer stores its result in `const int total` — immutable after last notification.
- Verify that all-zero-cost events produce total=0 — observer receives events but accumulates nothing.

### How the Test Cases Were Developed
TC-01 is the primary observer-accumulation result from the `flow` data. TC-02 traces the observer's running total after each notification to confirm event-processing order. TC-03 tests the observer's event-attribute access (`s.cost`) independently of the array. TC-04 checks the Scenario 1 label. TC-05 verifies the `const int total` as the immutable result of the observer's final state. TC-06 uses an all-zero-cost event array as a boundary case: the observer is notified but the events carry no payload, so total=0.

## Overview
Demonstrates Scenario 1 of the Observer pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Observer
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value 0
- **Then:** The computed total equals 5

### TC-02: Lambda processes each step once in order
- **Given:** Steps `{1, 1, 2, 1}` traversed left-to-right
- **When:** Lambda is applied at each position
- **Then:** Running totals are 1, 2, 4, 5

### TC-03: The cost field of Step is an int member accessible by reference
- **Given:** A `Step` initialized with `{2}`
- **When:** `s.cost` is accessed inside the lambda
- **Then:** The value 2 is read

### TC-04: Printed output contains the Scenario 1 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Observer Pattern | Scenario 1 | total=5`

### TC-05: The result is stored in a const int, ensuring no post-computation modification
- **Given:** `const int total = std::accumulate(...)`
- **When:** The value is printed
- **Then:** 5 is printed; no code can change `total` after initialization

### TC-06: Replacing step costs with zeros gives total=0
- **Given:** Array `{Step{0}, Step{0}, Step{0}, Step{0}}`
- **When:** Accumulate runs
- **Then:** Total equals 0

## Edge Cases
- A single-step array produces total equal to that step's cost
- Negative costs reduce the running sum below zero
- Very large costs can overflow; test data is safe

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Observer Pattern | Scenario 1 | total=5\n`
- Program exits with return code 0
