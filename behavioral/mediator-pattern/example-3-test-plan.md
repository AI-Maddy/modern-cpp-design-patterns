# Test Plan: example-3

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 3 file demonstrates the Mediator pattern where the mediating lambda is a free-function-equivalent (empty capture list `[]`), meaning the mediator has no associated closure object and no per-invocation state — each coordination step is performed purely as a function of the running total and the current participant's cost, without the mediator retaining any memory between coordinations.

### What to Test & How
- Verify the stateless mediator correctly coordinates `{1, 1, 2, 1}` to total=5 — accumulate result comparison.
- Verify the Scenario 3 label is present in stdout — exact string check.
- Verify the initial accumulator value of 0 is the additive identity — result equals the sum of participant costs with no offset.
- Verify stdout contains "Mediator Pattern | Scenario 3 | total=5" — stdout capture.
- Verify the lambda has an empty capture list — no closure state is associated with the mediator.
- Verify alternative participant sets that also produce total=5, e.g., a single `Step{5}` or `{Step{2}, Step{3}}`.

### How the Test Cases Were Developed
TC-01 is the canonical mediation result. TC-02 checks the Scenario 3 label. TC-03 was derived from the role of the initial value as the additive identity: if the mediator started with a non-zero accumulator, the result would be offset — this tests a specific correctness condition of the coordination setup. TC-04 checks the full output line. TC-05 specifically targets the empty-capture-list property of the Scenario 3 lambda, which means the mediator is equivalent to a free function. TC-06 shows alternative participant configurations that produce the same total=5, confirming the mediator generalises correctly.

## Overview
Demonstrates Scenario 3 of the Mediator pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-3.cpp`
- **Pattern:** Mediator
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value 0
- **Then:** The computed total equals 5

### TC-02: Scenario 3 label appears in output
- **Given:** The program runs
- **When:** stdout is captured
- **Then:** The line contains "Scenario 3"

### TC-03: The accumulate initial value is 0 (identity for integer addition)
- **Given:** Initial value = 0
- **When:** Accumulate runs over the array
- **Then:** The result equals the sum of all cost fields (no artificial offset)

### TC-04: Printed output contains the Scenario 3 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Mediator Pattern | Scenario 3 | total=5`

### TC-05: The lambda is not capturing anything, so it has no closure state
- **Given:** Empty capture list `[]`
- **When:** The lambda is created
- **Then:** It has no associated closure object and is equivalent to a free function

### TC-06: Replacing the step costs with `{5}` (one step) gives total=5
- **Given:** A one-element array `{Step{5}}`
- **When:** Accumulate runs
- **Then:** Total equals 5, the same numeric value as the canonical four-step array

## Edge Cases
- Two steps with costs that sum to 5 (`{2, 3}`) give the same total as the canonical four-step array
- Very large arrays do not affect correctness, only performance
- Zero-cost steps neither contribute to nor subtract from the total

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Mediator Pattern | Scenario 3 | total=5\n`
- Program exits with return code 0
