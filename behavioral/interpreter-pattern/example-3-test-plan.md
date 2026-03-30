# Test Plan: example-3

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 3 file demonstrates the Interpreter pattern's determinism property: the evaluation rule (lambda) is a pure function with no captured state, so interpreting the same expression `{1, 1, 2, 1}` multiple times always produces the same result (5). The file confirms that the interpreter is idempotent — repeated interpretation of the same terminal list produces the same value without side effects.

### What to Test & How
- Verify the expression `{1, 1, 2, 1}` evaluates to total=5 — accumulate result comparison.
- Verify the cost=2 terminal's unique contribution: mentally replacing it with cost=1 gives 4, so it contributes exactly 1 extra unit beyond a unit-cost terminal.
- Verify the interpreter is deterministic — calling accumulate on the same array multiple times always returns 5.
- Verify stdout contains "Interpreter Pattern | Scenario 3 | total=5" — stdout capture.
- Verify a single output line is produced — exactly one newline-terminated line written to stdout.
- Verify program exit code is 0.

### How the Test Cases Were Developed
TC-01 is the canonical expression evaluation result. TC-02 was derived from the unique structure of the `{1, 1, 2, 1}` expression: only one terminal has cost ≠ 1, making it the natural boundary case for contribution analysis. TC-03 specifically tests determinism, which is a defining property of an interpreter with a pure evaluation rule — if the lambda captured mutable state, repeated evaluations could give different results. TC-04 checks the Scenario 3 label. TC-05 and TC-06 test output completeness and process success as basic sanity checks for this scenario.

## Overview
Demonstrates Scenario 3 of the Interpreter pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-3.cpp`
- **Pattern:** Interpreter
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value 0
- **Then:** The computed total equals 5

### TC-02: The third step (cost=2) is the unique contributor of 2 to the total
- **Given:** Array `{1, 1, 2, 1}`
- **When:** The third element is mentally replaced with cost=1
- **Then:** Total would be 4, confirming the actual total of 5 is 1 more than that

### TC-03: std::accumulate with a stateless lambda is deterministic
- **Given:** The same array called multiple times in succession
- **When:** Accumulate runs each time
- **Then:** The result is always 5

### TC-04: Printed output contains the Scenario 3 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Interpreter Pattern | Scenario 3 | total=5`

### TC-05: Program produces a single output line followed by a newline
- **Given:** The main function's `std::cout` statement
- **When:** The program runs
- **Then:** Exactly one newline-terminated line is written to stdout

### TC-06: Program exit code is 0
- **Given:** `main()` returns 0
- **When:** The process terminates
- **Then:** The OS-reported exit code is 0

## Edge Cases
- Empty array range returns the initial accumulator value unchanged
- A one-element array with cost=5 returns 5
- Array of all-zero costs returns 0

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Interpreter Pattern | Scenario 3 | total=5\n`
- Program exits with return code 0
