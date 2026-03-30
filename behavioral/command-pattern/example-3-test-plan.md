# Test Plan: example-3

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 3 file demonstrates the Command pattern by showing how an invoker (`std::accumulate` + lambda) handles an empty command queue as a degenerate case: when no `Step` commands are present the invoker returns the initial value without invoking the lambda at all, which is the correct no-op behaviour for a command queue with zero pending commands.

### What to Test & How
- Verify the four-command queue `{1, 1, 2, 1}` produces total=5 — accumulate result comparison.
- Verify the empty-range degenerate case: `std::accumulate` with `begin == end` returns 0 (initial value) without invoking the lambda.
- Verify the lambda is not called when the command queue is empty — no side effects occur.
- Verify stdout contains "Command Pattern | Scenario 3 | total=5" — stdout capture.
- Verify the `Step` struct is a trivial aggregate with no constructors or destructors — confirm stack-only allocation.
- Verify the cost=2 command contributes proportionally — removing it reduces the total from 5 to 3.

### How the Test Cases Were Developed
TC-01 is the primary regression for the non-empty command queue. TC-02 and TC-03 were specifically motivated by the empty-range boundary: they probe the lowest-cardinality edge case (queue size 0), where the invoker must return the initial accumulator without dispatching any commands. TC-04 checks the Scenario 3 label. TC-05 tests the `Step` struct's memory model, which is relevant to confirm commands have no hidden resource management. TC-06 isolates the one command with a non-unit cost to confirm the invoker processes it distinctly.

## Overview
Demonstrates Scenario 3 of the Command pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-3.cpp`
- **Pattern:** Command
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value 0
- **Then:** The computed total equals 5

### TC-02: std::accumulate returns immediately for an empty range
- **Given:** An empty range (begin == end)
- **When:** `std::accumulate` is called with initial value 0
- **Then:** The result is 0 (initial value returned unchanged)

### TC-03: Lambda is not called when the range is empty
- **Given:** An empty iteration range
- **When:** Accumulate runs
- **Then:** Lambda is invoked 0 times; no side effects occur

### TC-04: Printed output contains the Scenario 3 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Command Pattern | Scenario 3 | total=5`

### TC-05: Step struct is a trivial aggregate with no constructors or destructors
- **Given:** `Step{1}` construction and destruction
- **When:** The array is initialized and destroyed
- **Then:** No dynamic allocation occurs; the struct is stack-allocated

### TC-06: The highest-cost step (cost=2) contributes proportionally to total
- **Given:** Array `{1, 1, 2, 1}` where one step has twice the cost of the others
- **When:** Accumulation runs
- **Then:** Removing that step would give total=3; its presence adds exactly 2

## Edge Cases
- All costs identical (e.g., `{2,2,2,2}`) produces total=8
- One step with very large cost dominates the sum
- Mixed positive and negative costs can produce totals less than any individual cost

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Command Pattern | Scenario 3 | total=5\n`
- Program exits with return code 0
