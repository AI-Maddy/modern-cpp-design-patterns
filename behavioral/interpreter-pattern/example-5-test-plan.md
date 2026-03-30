# Test Plan: example-5

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 5 file is the terminal scenario in the Interpreter pattern series, demonstrating that the evaluation rule (lambda, called exactly 4 times for the four terminals) is sufficient to interpret the full expression without any persistent interpreter state between terminal evaluations, and that the interpreter's output is deterministic and reproducible across multiple runs.

### What to Test & How
- Verify the expression `{1, 1, 2, 1}` evaluates to total=5 — accumulate result comparison.
- Verify the output label "Scenario 5" distinguishes this as the final scenario — stdout string check.
- Verify the lambda is invoked exactly 4 times for a 4-element terminal list — call-count assertion.
- Verify stdout contains "Interpreter Pattern | Scenario 5 | total=5" — stdout capture.
- Verify `Step` is a trivially copyable aggregate — confirms terminal objects can be safely used in constexpr contexts.
- Verify the interpreter produces the same result across multiple runs — determinism check.

### How the Test Cases Were Developed
TC-01 is the canonical expression evaluation result. TC-02 checks the Scenario 5 label as the series terminator. TC-03 was derived by mapping the number of lambda invocations to the number of terminals: exactly 4 invocations for 4 terminals confirms the interpreter visits every terminal exactly once (no skip, no double-visit). TC-04 validates the full output format. TC-05 tests the `Step` struct's trivial-copy property since constexpr evaluation of terminals requires trivially copyable types. TC-06 confirms cross-run determinism: a non-deterministic interpreter (e.g., using random initialisation) would fail this check.

## Overview
Demonstrates Scenario 5 of the Interpreter pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-5.cpp`
- **Pattern:** Interpreter
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value 0
- **Then:** The computed total equals 5

### TC-02: Output contains "Scenario 5" to distinguish from other scenarios
- **Given:** The program runs
- **When:** stdout is captured
- **Then:** The line contains "Scenario 5" and not "Scenario 1" through "Scenario 4"

### TC-03: Accumulate lambda processes each step exactly once
- **Given:** A four-element array
- **When:** `std::accumulate(flow.begin(), flow.end(), ...)` runs
- **Then:** The lambda is invoked exactly 4 times

### TC-04: Printed output contains the Scenario 5 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Interpreter Pattern | Scenario 5 | total=5`

### TC-05: Step is a trivially copyable aggregate
- **Given:** `Step s{1}`
- **When:** `s` is copied (e.g., into the lambda parameter by value would work)
- **Then:** `s.cost` is 1 in the copy, demonstrating trivial copy semantics

### TC-06: Total remains consistent across multiple program executions
- **Given:** The program binary is run multiple times with the same input
- **When:** stdout is captured each time
- **Then:** Every run produces `total=5`, confirming deterministic behaviour

## Edge Cases
- A flow where all costs are the maximum positive int would overflow; test data avoids this
- Zero-length range produces 0 (the initial accumulator value)
- Mixed positive and negative costs can produce zero total

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Interpreter Pattern | Scenario 5 | total=5\n`
- Program exits with return code 0
