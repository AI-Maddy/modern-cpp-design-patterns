# Test Plan: example-1

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 1 file demonstrates the Mediator pattern in a cost-coordination scenario: the `constexpr std::array<Step, 4>` holds four participants (Steps), and `std::accumulate` with the lambda acts as the mediator that coordinates communication between them — no Step directly references another; instead, all interactions (cost additions) are routed through the mediator's lambda, which maintains the running total.

### What to Test & How
- Verify the mediator coordinates all four participants to produce total=5 — accumulate result comparison.
- Verify the lambda mediates the interaction correctly for any `(running_sum, Step)` pair — unit test: sum=3, Step{2} → result=5.
- Verify the four participants are encoded at compile time with correct costs `{1, 1, 2, 1}`.
- Verify stdout contains "Mediator Pattern | Scenario 1 | total=5" — stdout capture.
- Verify the mediator does not mutate any participant — `std::accumulate` is non-mutating over the source array.
- Verify removing the cost=2 participant reduces the mediated total from 5 to 3.

### How the Test Cases Were Developed
TC-01 is the primary mediation result from the four-participant array. TC-02 tests the mediator lambda directly with a known pair to confirm the coordination logic is correct independently of the array. TC-03 verifies the compile-time encoding of participants in the array, which is the data structure the mediator coordinates over. TC-04 checks the Scenario 1 label. TC-05 confirms the mediator does not corrupt the participant data during coordination. TC-06 removes the cost=2 participant to verify the mediator's sensitivity — if the mediator bypassed a participant, this test would expose it.

## Overview
Demonstrates Scenario 1 of the Mediator pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Mediator
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value 0 and a cost-summing lambda
- **Then:** The computed total equals 5

### TC-02: Lambda adds each step cost to the running accumulator
- **Given:** Running sum=3 and `Step{2}`
- **When:** Lambda is invoked
- **Then:** Returns 5

### TC-03: The four-element array encodes costs at compile time
- **Given:** `constexpr std::array<Step, 4> flow{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** Inspected at compile or runtime
- **Then:** The four cost values are fixed as 1, 1, 2, 1

### TC-04: Printed output contains the Scenario 1 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Mediator Pattern | Scenario 1 | total=5`

### TC-05: std::accumulate does not mutate the source array
- **Given:** The constexpr array is read-only
- **When:** Accumulate runs over it
- **Then:** The array's elements are unchanged after the call

### TC-06: Removing the step with cost=2 from the array would reduce total to 3
- **Given:** A three-element array `{Step{1}, Step{1}, Step{1}}`
- **When:** Accumulate runs
- **Then:** Total equals 3

## Edge Cases
- An empty array (size 0) returns the initial value 0
- Costs of INT_MIN would underflow; test data avoids this
- All costs equal to 1 for N steps gives total=N

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Mediator Pattern | Scenario 1 | total=5\n`
- Program exits with return code 0
