# Test Plan: example-4

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 4 file demonstrates the Mediator pattern with an emphasis on the immutability of the coordination result: the `const int total` variable holds the mediator's final output and cannot be changed after mediation completes, ensuring the mediated result is observed in exactly the state it was produced — a key property for a mediator that coordinates a one-shot, non-interactive workflow.

### What to Test & How
- Verify the mediator produces total=5 for `{1, 1, 2, 1}` — accumulate result comparison.
- Verify the Scenario 4 label appears in stdout — exact string check.
- Verify `const int total` is immutable after mediation — the printed value must equal the accumulate result and cannot be reassigned.
- Verify stdout contains "Mediator Pattern | Scenario 4 | total=5" — stdout capture.
- Verify the `cost` field of any `Step` is readable as a plain integer expression `s.cost` — field-access unit test.
- Verify the mediated result is memory-address-independent — the total equals 5 regardless of how the array is laid out.

### How the Test Cases Were Developed
TC-01 is the canonical mediation result from the `flow` array. TC-02 checks the Scenario 4 label. TC-03 tests the `const` immutability of `total`, which is a specific property of this scenario's result variable — if `total` were mutable it could be corrupted before printing. TC-04 validates the full output format. TC-05 tests `s.cost` field access directly, confirming the mediator reads the correct participant attribute. TC-06 confirms the result is independent of memory layout, which is a correctness property of the array iterator approach.

## Overview
Demonstrates Scenario 4 of the Mediator pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-4.cpp`
- **Pattern:** Mediator
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value 0
- **Then:** The computed total equals 5

### TC-02: Output label is "Scenario 4"
- **Given:** The program runs
- **When:** stdout is captured
- **Then:** The line contains "Scenario 4"

### TC-03: The total variable is const, ensuring its value cannot change after accumulation
- **Given:** `const int total = std::accumulate(...)`
- **When:** Any statement after this line is inspected
- **Then:** `total` is immutable and retains the value 5 through to the cout statement

### TC-04: Printed output contains the Scenario 4 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Mediator Pattern | Scenario 4 | total=5`

### TC-05: The cost field of Step is readable by value expression `s.cost`
- **Given:** Any Step struct initialized with an integer
- **When:** `s.cost` is evaluated
- **Then:** The stored integer is returned

### TC-06: Accumulation result is independent of how the steps are physically stored in memory
- **Given:** The array is laid out contiguously in memory
- **When:** The iterator range covers all elements
- **Then:** The total is always 5 regardless of memory address

## Edge Cases
- Reordering the steps does not change the total (integer addition is commutative)
- A step with cost=0 neither increases nor decreases the total
- Two arrays with different elements but the same element sum produce the same total

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Mediator Pattern | Scenario 4 | total=5\n`
- Program exits with return code 0
