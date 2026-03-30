# Test Plan: example-5

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 5 file is the final in the Iterator pattern series, demonstrating that the captureless lambda used as the per-element iterator operation has no closure state — each invocation depends only on the iterator-provided element and the accumulated value, making the iterator traversal fully stateless between positions and confirming the pattern's clean separation between traversal logic and element access.

### What to Test & How
- Verify the complete four-element traversal of `{1, 1, 2, 1}` produces total=5 — accumulate result comparison.
- Verify Scenario 5 is the final scenario and its label is "Scenario 5" — stdout string check.
- Verify the lambda has an empty capture list `[]` — no external state is captured or mutated between iterator positions.
- Verify stdout contains "Iterator Pattern | Scenario 5 | total=5" — stdout capture.
- Verify program exits with code 0 after the traversal and print.
- Verify the iterator's per-element operation is specifically additive — confirm a multiply-based operation on the same data would give a different result (2, not 5).

### How the Test Cases Were Developed
TC-01 is the canonical traversal total from the `flow` data. TC-02 checks the Scenario 5 label as the series terminus. TC-03 tests the empty-capture-list property: a stateless lambda at each iterator position is the purest form of an iterator-applied operation — this directly addresses a potential defect where captured mutable state could cause different results across positions. TC-04 validates the full output line. TC-05 verifies clean process exit. TC-06 was derived by substituting a multiply operation for the add operation on the same data: since `1×1×2×1=2 ≠ 5`, this confirms the original operation is specifically addition, not some other binary operation that happened to give 5.

## Overview
Demonstrates Scenario 5 of the Iterator pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-5.cpp`
- **Pattern:** Iterator
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value 0
- **Then:** The computed total equals 5

### TC-02: Scenario 5 is the final scenario file for the iterator pattern
- **Given:** Five example files exist (example-1 through example-5)
- **When:** This file is identified by name
- **Then:** It is the last in the series; its output should use the "Scenario 5" label

### TC-03: Lambda closure captures nothing (empty capture list)
- **Given:** Lambda `[](int sum, const Step& s) { return sum + s.cost; }`
- **When:** The lambda is inspected
- **Then:** No variables are captured from the enclosing scope; it is stateless

### TC-04: Printed output contains the Scenario 5 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Iterator Pattern | Scenario 5 | total=5`

### TC-05: Program exits with code 0 after printing
- **Given:** `main()` returns 0 after the output statement
- **When:** The process exits
- **Then:** Exit code is 0

### TC-06: Applying a different binary operator (e.g., multiply) would produce a different result
- **Given:** The same array `{1, 1, 2, 1}` but a multiply-based lambda `sum * s.cost`
- **When:** `std::accumulate` runs with initial=1
- **Then:** Result would be 2, confirming the original add-lambda is specifically a sum

## Edge Cases
- Negative costs reduce the total and are valid for the int type
- Costs summing to 0 produce `total=0` in the output
- The pattern name in the output string is "Iterator Pattern" (not abbreviated)

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Iterator Pattern | Scenario 5 | total=5\n`
- Program exits with return code 0
