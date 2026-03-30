# Test Plan: example-4

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 4 file demonstrates the State pattern with an emphasis on the safety of the binary operator: the lambda used for state accumulation is guaranteed not to throw exceptions for valid `int` operands, making the four-state traversal exception-safe by construction — the `cost` field is a plain `int` and integer addition over the test data cannot overflow.

### What to Test & How
- Verify the no-throw state accumulation of `{1, 1, 2, 1}` produces total=5 — accumulate result comparison.
- Verify the Scenario 4 label appears in stdout — exact string check.
- Verify the lambda does not throw for valid int inputs — confirm no exception is raised for the canonical data.
- Verify stdout contains "State Pattern | Scenario 4 | total=5" — stdout capture.
- Verify the `cost` field is a direct plain int member — `s.cost` access requires no dereferencing.
- Verify an alternative two-state array `{Step{3}, Step{2}}` also gives total=5.

### How the Test Cases Were Developed
TC-01 is the canonical four-state accumulation result. TC-02 checks the Scenario 4 label. TC-03 tests the no-throw property of the lambda — for small positive `int` costs there is no overflow, so the binary operation is exception-safe; this is relevant for production use of the State pattern. TC-04 validates the full output format. TC-05 tests the `cost` field as a plain int (no pointers, no references) to confirm direct member access. TC-06 uses an alternative two-state array `{3, 2}` that also sums to 5 — same total, fewer states, confirming the accumulation is sum-based.

## Overview
Demonstrates Scenario 4 of the State pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-4.cpp`
- **Pattern:** State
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

### TC-03: The binary lambda does not throw exceptions
- **Given:** The lambda `[](int sum, const Step& s) { return sum + s.cost; }`
- **When:** Called with valid int values
- **Then:** No exception is thrown; the function always returns a valid int

### TC-04: Printed output contains the Scenario 4 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `State Pattern | Scenario 4 | total=5`

### TC-05: The cost field of each Step is a plain int (not a reference or pointer)
- **Given:** `struct Step { int cost; }`
- **When:** `s.cost` is accessed
- **Then:** A direct integer value is read; no dereferencing is needed

### TC-06: Accumulating costs `{3, 2}` gives total=5, same as the canonical array
- **Given:** A two-element array `{Step{3}, Step{2}}`
- **When:** Accumulate runs with initial=0
- **Then:** Total equals 5

## Edge Cases
- Accessing `s.cost` from a zero-initialized Step gives 0
- The array is never modified during or after accumulation
- A cost field of INT_MAX would cause overflow if added to another large value; test data avoids this

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `State Pattern | Scenario 4 | total=5\n`
- Program exits with return code 0
