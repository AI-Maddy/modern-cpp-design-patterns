# Test Plan: example-1

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 1 file demonstrates the Command pattern in a cost-aggregation context: each `Step` struct encapsulates a cost command to be executed, and the lambda passed to `std::accumulate` is the invoker that dispatches each command in sequence, extracting the `cost` payload and accumulating it into the running total.

### What to Test & How
- Verify the four-command sequence `{1, 1, 2, 1}` produces total=5 — compare accumulate result to 5.
- Verify the lambda correctly invokes the cost-extraction command for any `(sum, Step)` pair — unit-level test: sum=2, Step{3} → result=5.
- Verify the initial accumulator value of 0 is the neutral element for the addition command — result equals the pure cost sum with no offset.
- Verify stdout contains "Command Pattern | Scenario 1 | total=5" — stdout capture.
- Verify the `Step` aggregate is initialised correctly — `Step{2}` gives `s.cost == 2`.
- Verify all four commands are executed — confirm partial sums after each command are 1, 2, 4, 5.

### How the Test Cases Were Developed
TC-01 is the canonical four-command invocation from the actual `flow` array. TC-02 was derived by isolating a single lambda call to test the command dispatcher independently of the array. TC-03 verifies the role of the initial value as a neutral element — if it were non-zero the total would be offset, representing a mis-configured invoker. TC-04 checks the Scenario 1 label in the exact output format. TC-05 tests `Step` aggregate initialisation as a precondition for all command payload tests. TC-06 traces cumulative command execution to confirm no command is skipped or double-counted.

## Overview
Demonstrates Scenario 1 of the Command pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Command
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value 0 and a lambda summing `cost` fields
- **Then:** The computed total equals 5

### TC-02: Lambda returns sum + cost for each step
- **Given:** Running sum of 2 and `Step{3}`
- **When:** The lambda is applied
- **Then:** The result is 5

### TC-03: Accumulation initial value of 0 is a neutral element for addition
- **Given:** Any array of steps
- **When:** Initial value is 0
- **Then:** The result equals the sum of all cost fields

### TC-04: Printed output contains the Scenario 1 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Command Pattern | Scenario 1 | total=5`

### TC-05: Step struct is aggregate-initialised correctly
- **Given:** `Step s{2}`
- **When:** `s.cost` is accessed
- **Then:** Value is 2

### TC-06: All four elements are summed, not just a subset
- **Given:** The four-element flow array
- **When:** Accumulate iterates all four elements
- **Then:** Partial sums are 1, 2, 4, 5 after each step

## Edge Cases
- An array of all zero-cost steps produces total=0
- A single-element array returns that element's cost
- Very large cost values could overflow int; the test data is within safe range

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Command Pattern | Scenario 1 | total=5\n`
- Program exits with return code 0
