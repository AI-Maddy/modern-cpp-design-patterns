# Test Plan: example-2

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 2 file demonstrates the Interpreter pattern with an emphasis on the `const int total` result: the interpreter evaluates the expression `cost[0]+cost[1]+cost[2]+cost[3]` using the lambda rule and stores the result in an immutable `total`, confirming that the interpreted result is captured once and cannot be re-evaluated or modified before being output.

### What to Test & How
- Verify the expression `{1, 1, 2, 1}` is interpreted to total=5 — accumulate result comparison.
- Verify the output label is "Scenario 2" — stdout string check for exact scenario number.
- Verify `std::accumulate` returns and stores a single `const int total` — the variable is initialised once and the printed value equals the interpretation result.
- Verify stdout contains "Interpreter Pattern | Scenario 2 | total=5" — stdout capture.
- Verify the interpreter does not mutate the terminal (Step) objects during evaluation — `const Step& s` in lambda.
- Verify partial expression evaluation: evaluating only the first two terminals gives sub-total 2.

### How the Test Cases Were Developed
TC-01 exercises the full expression evaluation from the `flow` array. TC-02 checks the Scenario 2 label to ensure output uniqueness. TC-03 tests the immutability of the interpreted result — the `const int total` is a key correctness property of this scenario. TC-04 validates the complete output line. TC-05 tests that terminals are not modified during interpretation, which is required for a correct pure interpreter. TC-06 uses a partial-range accumulate `(begin, begin+2)` to verify sub-expression evaluation giving 2 — this is a meaningful boundary case for the interpreter.

## Overview
Demonstrates Scenario 2 of the Interpreter pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** Interpreter
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value 0
- **Then:** The computed total equals 5

### TC-02: Output label is "Scenario 2" not "Scenario 1" or any other
- **Given:** The program runs
- **When:** stdout is captured
- **Then:** The line contains "Scenario 2"

### TC-03: std::accumulate is called once and the result is stored in a const int
- **Given:** `const int total = std::accumulate(...)`
- **When:** The program reaches the print statement
- **Then:** `total` holds the value 5 and is immutable thereafter

### TC-04: Printed output contains the Scenario 2 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Interpreter Pattern | Scenario 2 | total=5`

### TC-05: The cost-summing lambda does not modify the Step objects
- **Given:** Steps constructed with specific costs
- **When:** The lambda accesses `s.cost` by const reference
- **Then:** The original array is unchanged after accumulation

### TC-06: Partial accumulation over the first two steps gives sub-total 2
- **Given:** Array `{1, 1, 2, 1}` and range limited to first two elements
- **When:** `std::accumulate(flow.begin(), flow.begin()+2, 0, lambda)` runs
- **Then:** Result is 2

## Edge Cases
- Using `std::accumulate` with a non-default initial value shifts the result
- An array where all costs are the same produces total = count * cost
- Processing a reversed array produces the same total (addition is commutative)

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Interpreter Pattern | Scenario 2 | total=5\n`
- Program exits with return code 0
