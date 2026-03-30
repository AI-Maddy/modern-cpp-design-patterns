# Test Plan: example-4

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 4 file demonstrates the Command pattern with an emphasis on the immutability of the executed result: the `const int total` variable captures the outcome of dispatching all four `Step` commands through the lambda invoker, and its `const` qualifier guarantees that the result of command execution cannot be altered by later code before being observed (printed).

### What to Test & How
- Verify the four-command sequence `{1, 1, 2, 1}` produces total=5 — accumulate result comparison.
- Verify `const int total` is immutable after command execution — any attempt to assign to it would be a compile-time error; at runtime the printed value must equal the accumulate result.
- Verify the lambda invoker is equivalent to a manual loop that sums command costs — both approaches give 5 for the same data.
- Verify stdout contains "Command Pattern | Scenario 4 | total=5" — stdout capture.
- Verify the command queue has exactly 4 items — `flow.size() == 4`.
- Verify the effect of changing the initial accumulator — initial=10 shifts the result to 15, confirming the initial value adds to the dispatched total.

### How the Test Cases Were Developed
TC-01 is the canonical four-command dispatch result. TC-02 tests the `const` correctness of the result variable, which is a key property of Scenario 4 (the result of command execution is immutable). TC-03 compares the lambda invoker to a manual loop as an alternative computation, confirming the lambda is the correct implementation of the binary operation. TC-04 checks the Scenario 4 label. TC-05 verifies the command-queue size to confirm no commands were accidentally dropped or added. TC-06 demonstrates the role of the initial accumulator by shifting it to 10 and expecting 15, ruling out any hard-coded result.

## Overview
Demonstrates Scenario 4 of the Command pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-4.cpp`
- **Pattern:** Command
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value 0
- **Then:** The computed total equals 5

### TC-02: Result `total` is declared const and not modified after assignment
- **Given:** `const int total = std::accumulate(...)`
- **When:** Any code after the assignment runs
- **Then:** `total` cannot be reassigned; the value observed at print time equals the accumulate result

### TC-03: std::accumulate with a lambda produces same result as explicit loop
- **Given:** The same `{1, 1, 2, 1}` data
- **When:** An equivalent manual loop sums the costs
- **Then:** Both approaches give 5, confirming the lambda correctly implements the cost-sum operation

### TC-04: Printed output contains the Scenario 4 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Command Pattern | Scenario 4 | total=5`

### TC-05: The four-element array has size 4 as deduced from the template parameter
- **Given:** `std::array<Step, 4>`
- **When:** `flow.size()` is checked
- **Then:** The size is exactly 4

### TC-06: Modifying the initial accumulator value shifts the total by that amount
- **Given:** The same array but initial value of 10
- **When:** `std::accumulate` runs
- **Then:** The result is 15 (10 + 5), demonstrating the role of the initial value

## Edge Cases
- Using `std::accumulate` with a product lambda instead of a sum lambda would give a different result
- An array of all ones of size N gives total=N
- Integer wrap-around for very large costs is a concern but not triggered by the test data

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Command Pattern | Scenario 4 | total=5\n`
- Program exits with return code 0
