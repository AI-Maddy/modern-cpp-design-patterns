# Test Plan: example-2

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 2 file demonstrates the Chain of Responsibility pattern through sequential cost accumulation: each `Step` in the four-element array acts as a handler in the chain, and `std::accumulate` with the cost-summing lambda is the mechanism that passes responsibility (the running total) from one handler to the next, ensuring each `Step` contributes its `cost` before the result is forwarded.

### What to Test & How
- Verify the four-handler chain `{1, 1, 2, 1}` produces total=5 — compare `std::accumulate` result to 5.
- Verify the initial accumulator value of 0 introduces no offset — confirm result is the pure cost sum.
- Verify the lambda's additive step for each successive handler — trace running totals 0→1→2→4→5.
- Verify stdout contains "Chain Of Responsibility Pattern | Scenario 2 | total=5" — stdout capture.
- Verify all four handlers are visited in iteration order — confirm the full range `[begin, end)` is traversed.
- Verify cost-change sensitivity — replacing one handler's cost (e.g., second step cost=3) changes the total to 7.

### How the Test Cases Were Developed
TC-01 derives from the canonical `{1, 1, 2, 1}` data, covering the complete chain traversal. TC-02 and TC-03 were developed to verify the two independent components of accumulation: the neutral initial value and the incremental lambda application at each of the four chain links. TC-04 ensures the scenario label "Scenario 2" is correctly printed, distinguishing this file from example-1. TC-05 confirms full-range iteration — an off-by-one in the range would leave a handler unvisited. TC-06 changes a single handler's cost to verify sensitivity, ruling out accidental hard-coding of 5.

## Overview
Demonstrates Scenario 2 of the Chain of Responsibility pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** Chain of Responsibility
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value 0 and the cost-summing lambda
- **Then:** The computed total equals 5

### TC-02: Initial accumulator value of 0 does not offset result
- **Given:** The same four-step flow
- **When:** The accumulator starts at 0
- **Then:** The result is exactly 5 with no extra offset

### TC-03: Lambda correctly adds each step cost to the running sum
- **Given:** Running sum of 0 and a `Step{1}`
- **When:** The lambda is applied
- **Then:** Returns 1; applied again with `Step{1}` returns 2; with `Step{2}` returns 4; with `Step{1}` returns 5

### TC-04: Printed output contains the Scenario 2 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Chain Of Responsibility Pattern | Scenario 2 | total=5`

### TC-05: All four steps are visited in iteration order
- **Given:** A four-element constexpr array
- **When:** `std::accumulate` iterates from `flow.begin()` to `flow.end()`
- **Then:** Each element is processed exactly once in sequence

### TC-06: Replacing a step cost changes the output total
- **Given:** An equivalent array where the second step has `cost = 3` instead of 1
- **When:** `std::accumulate` runs
- **Then:** The total equals 7, showing the lambda is sensitive to each element's cost

## Edge Cases
- An array where all costs are 0 produces total=0
- A step with a negative cost reduces the accumulated total
- Changing iteration range to a sub-range (e.g., first two steps) produces partial sum

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Chain Of Responsibility Pattern | Scenario 2 | total=5\n`
- Program exits with return code 0
