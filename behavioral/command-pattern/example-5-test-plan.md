# Test Plan: example-5

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 5 file is the final in the Command pattern series and demonstrates that the same four-command dispatch (Step costs `{1, 1, 2, 1}`, lambda invoker, initial value 0) consistently produces total=5 across all five scenarios, confirming that the command-invoker mechanism is deterministic and that only the scenario label in the output string changes across the series.

### What to Test & How
- Verify the four-command dispatch `{1, 1, 2, 1}` produces total=5 — accumulate result comparison.
- Verify the Scenario 5 label appears and no earlier scenario number (1–4) is used — stdout string check.
- Verify the output pattern name string is "Command Pattern" (exact case) — literal string match in stdout.
- Verify stdout contains "Command Pattern | Scenario 5 | total=5" — full stdout capture.
- Verify the lambda with `Step` costs is equivalent to summing a plain int array `{1, 1, 2, 1}` — compare both approaches to 5.
- Verify sensitivity: removing the cost=2 command from a three-element array reduces the total to 3.

### How the Test Cases Were Developed
TC-01 is the canonical total from the `flow` array. TC-02 confirms the Scenario 5 label as the terminal case in the series — any reuse of an earlier scenario number would be caught. TC-03 tests the exact pattern-name string since all five files share identical logic and only the label string differentiates them. TC-04 validates the complete output line. TC-05 uses an isomorphism between `Step` cost accumulation and plain int accumulation to confirm the lambda is operating correctly on the `cost` field. TC-06 removes the cost=2 command to measure its isolated contribution, providing a boundary case distinct from the full four-command result.

## Overview
Demonstrates Scenario 5 of the Command pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-5.cpp`
- **Pattern:** Command
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value 0
- **Then:** The computed total equals 5

### TC-02: Scenario 5 is the last scenario and shares identical logic with 1–4
- **Given:** All five example files for the command pattern
- **When:** Each is executed
- **Then:** All produce `total=5`; they differ only in the scenario label printed

### TC-03: The output label contains the exact pattern name "Command Pattern"
- **Given:** The program runs
- **When:** stdout is captured
- **Then:** The line starts with "Command Pattern" (case-sensitive match)

### TC-04: Printed output contains the Scenario 5 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Command Pattern | Scenario 5 | total=5`

### TC-05: std::accumulate with cost-summing lambda is equivalent to summing an int array {1,1,2,1}
- **Given:** The cost fields of each Step equal the values in `{1, 1, 2, 1}`
- **When:** Either the Step array or a plain int array is accumulated
- **Then:** Both produce 5

### TC-06: Removing the highest-cost step from the array reduces total to 3
- **Given:** An equivalent array `{1, 1, 1}` (three steps, cost=1 each)
- **When:** Accumulate runs
- **Then:** Total equals 3, confirming the step with cost=2 contributes 2

## Edge Cases
- Empty flow (size 0) returns initial accumulator value 0
- All steps having the same cost produces total = count * cost
- Negative cost steps make the total less than the count of positive-cost steps

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Command Pattern | Scenario 5 | total=5\n`
- Program exits with return code 0
