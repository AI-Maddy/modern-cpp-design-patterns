# Test Plan: example-5

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 5 file is the final Visitor pattern demonstration, confirming that the visitor (lambda with `[]` capture list) maintains no state between element visitations — each invocation of the visitor is independent, relying only on the accumulator value passed in by `std::accumulate` and the current element's `cost` field, with no persistent closure state carried from one visitation to the next.

### What to Test & How
- Verify the stateless visitor accumulates all four Steps `{1, 1, 2, 1}` to total=5 — accumulate result comparison.
- Verify the Scenario 5 label appears in stdout — exact string check.
- Verify this is the final scenario in the Visitor series and all five are consistent — cross-scenario check.
- Verify stdout contains "Visitor Pattern | Scenario 5 | total=5" — stdout capture.
- Verify the visitor has no state between invocations — empty capture list `[]` means no closure state.
- Verify the program is deterministic — running it five consecutive times always produces the same output.

### How the Test Cases Were Developed
TC-01 is the canonical stateless-visitor result. TC-02 checks the Scenario 5 label as the series terminus. TC-03 confirms all five scenarios are consistent: since the Visitor pattern applies the same visitor to the same structure in all five examples, they must all produce total=5. TC-04 validates the full output format. TC-05 specifically tests the visitor's statelessness — the `[]` capture confirms no state persists between the four visitation calls, which is a correctness requirement for a pure functional visitor. TC-06 tests reproducibility across multiple runs: a deterministic visitor with no I/O side effects must produce identical output every time.

## Overview
Demonstrates Scenario 5 of the Visitor pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-5.cpp`
- **Pattern:** Visitor
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value 0
- **Then:** The computed total equals 5

### TC-02: Output label is "Scenario 5"
- **Given:** The program runs
- **When:** stdout is captured
- **Then:** The line contains "Scenario 5"

### TC-03: Example-5 is the final visitor scenario and confirms pattern consistency
- **Given:** All five visitor example files
- **When:** Each is compiled and run
- **Then:** All produce `total=5`; labels are the only difference

### TC-04: Printed output contains the Scenario 5 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Visitor Pattern | Scenario 5 | total=5`

### TC-05: The visitor does not accumulate state between invocations
- **Given:** The lambda has no capture list `[]`
- **When:** It is called for each Step
- **Then:** Each invocation is independent; the only persistent state is the accumulator passed in by value

### TC-06: Running this file five consecutive times always gives the same output
- **Given:** The program is deterministic (no randomness, no I/O side effects)
- **When:** Run five times
- **Then:** All five runs produce `Visitor Pattern | Scenario 5 | total=5`

## Edge Cases
- An array of two elements `{Step{3}, Step{2}}` produces the same total (5) as the canonical array
- A flow of all identical steps (e.g., five Steps with cost=1) gives total=5 with a five-element array
- Costs summing to exactly 0 produce `total=0` in the output

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Visitor Pattern | Scenario 5 | total=5\n`
- Program exits with return code 0
