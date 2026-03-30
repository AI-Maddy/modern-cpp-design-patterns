# Test Plan: example-1

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 1 file demonstrates the Interpreter pattern as a cost-expression evaluator: each `Step` struct is a terminal expression whose numeric value is its `cost` field, the lambda is the evaluation rule that reduces each terminal, and `std::accumulate` is the interpreter engine that evaluates the entire expression `cost[0] + cost[1] + cost[2] + cost[3]` by walking the terminal list and applying the rule left-to-right.

### What to Test & How
- Verify the complete expression `{1+1+2+1}` evaluates to 5 — compare accumulate result to 5.
- Verify the evaluation rule (lambda) correctly reduces `(running_sum, terminal)` to `running_sum + terminal.cost`.
- Verify the `constexpr` array of terminals is fixed at compile time and cannot be mutated during evaluation.
- Verify stdout contains "Interpreter Pattern | Scenario 1 | total=5" — stdout capture.
- Verify all four terminals are evaluated — trace intermediate results 1, 2, 4, 5.
- Verify that zeroing the cost=2 terminal reduces the evaluated expression result from 5 to 3.

### How the Test Cases Were Developed
TC-01 is the primary expression-evaluation result from the `flow` data. TC-02 was derived by isolating a single terminal evaluation: with running_sum=4 and terminal cost=1, the rule should return 5 — this checks the evaluation rule independently of the array. TC-03 tests the `constexpr` immutability of the terminal list, which is fundamental to a correct interpreter (terminals should not change during evaluation). TC-04 checks the exact Scenario 1 label. TC-05 confirms all four terminals are evaluated by tracing the sequence 1, 2, 4, 5. TC-06 zeroes one terminal to verify the interpreter's sensitivity to individual terminal values.

## Overview
Demonstrates Scenario 1 of the Interpreter pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Interpreter
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value 0 and the cost-summing lambda
- **Then:** The computed total equals 5

### TC-02: Lambda computes sum + cost for every element
- **Given:** A running sum of 4 and `Step{1}`
- **When:** The lambda is applied
- **Then:** The result is 5

### TC-03: constexpr array guarantees compile-time evaluation of the data layout
- **Given:** `constexpr std::array<Step, 4> flow{...}`
- **When:** The array is accessed at runtime
- **Then:** The cost values are fixed as `{1, 1, 2, 1}` and cannot be mutated

### TC-04: Printed output contains the Scenario 1 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Interpreter Pattern | Scenario 1 | total=5`

### TC-05: All four steps are included in the sum
- **Given:** Array `{1, 1, 2, 1}` with 4 elements
- **When:** Accumulate processes the full range
- **Then:** The running sum after each element is 1, 2, 4, 5

### TC-06: Replacing cost=2 step with cost=0 gives total=3
- **Given:** Equivalent array `{1, 1, 0, 1}`
- **When:** Accumulate runs
- **Then:** Total equals 3, confirming the step with cost=2 contributes 2

## Edge Cases
- An array of steps all with cost=0 gives total=0
- A one-element array `{Step{5}}` gives total=5
- Negative costs reduce the total and are valid integer values

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Interpreter Pattern | Scenario 1 | total=5\n`
- Program exits with return code 0
