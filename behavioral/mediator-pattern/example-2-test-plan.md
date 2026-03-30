# Test Plan: example-2

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 2 file demonstrates the Mediator pattern with the lambda as a coordination rule that operates on the `cost` field of each `Step` participant — the lambda accesses `s.cost` as the only communication channel between participants and the mediator, keeping each Step decoupled from all others while the mediator accumulates the coordinated result.

### What to Test & How
- Verify the mediator coordinates `{1, 1, 2, 1}` to total=5 — accumulate result comparison.
- Verify Scenario 2 label is distinct from Scenario 1 — compare the two files' stdout strings, confirming only the scenario number differs.
- Verify the lambda uses `s.cost` to access the participant's contribution — confirm correct field access.
- Verify stdout contains "Mediator Pattern | Scenario 2 | total=5" — stdout capture.
- Verify the first-half/second-half split: `{1, 1}` gives sub-total 2 and `{2, 1}` gives sub-total 3, combining to 5.
- Verify the program terminates with exit code 0.

### How the Test Cases Were Developed
TC-01 is the full mediation total. TC-02 specifically tests the Scenario 2 label to confirm output uniqueness versus Scenario 1. TC-03 verifies the lambda accesses `s.cost` correctly — if the mediator accessed a wrong field or used a wrong expression, the total would not be 5. TC-04 validates the complete output format. TC-05 decomposes the four-participant mediation into two halves to verify the mediator processes both sub-groups correctly: first half (costs 1+1=2) and second half (costs 2+1=3). TC-06 checks exit code 0 as a basic sanity check.

## Overview
Demonstrates Scenario 2 of the Mediator pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** Mediator
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value 0
- **Then:** The computed total equals 5

### TC-02: Output label distinguishes Scenario 2 from Scenario 1
- **Given:** Both example-1 and example-2 run
- **When:** Their stdout lines are compared
- **Then:** They are identical except for the scenario number

### TC-03: Lambda uses `s.cost` to access the cost field
- **Given:** A `Step` struct with only a `cost` member
- **When:** The lambda accesses `s.cost`
- **Then:** The correct integer value is returned for any given Step

### TC-04: Printed output contains the Scenario 2 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Mediator Pattern | Scenario 2 | total=5`

### TC-05: Summing the first half of the array gives 2 and second half gives 3
- **Given:** First half `{1, 1}` sums to 2; second half `{2, 1}` sums to 3
- **When:** They are combined
- **Then:** Total is 5, confirming the split is consistent with the full result

### TC-06: Program terminates with exit code 0
- **Given:** `main()` returns 0
- **When:** The process exits
- **Then:** Exit code is 0

## Edge Cases
- Accumulating over zero elements returns the initial value
- Negative cost members reduce the total below the count of steps
- Large positive costs can overflow int if unchecked; test data is safe

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Mediator Pattern | Scenario 2 | total=5\n`
- Program exits with return code 0
