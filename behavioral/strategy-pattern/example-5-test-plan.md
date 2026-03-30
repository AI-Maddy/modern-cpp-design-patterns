# Test Plan: example-5

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 5 file is the final Strategy pattern demonstration, confirming that the sum strategy is consistent across all five scenarios: all five examples apply the same lambda strategy to the same `{1, 1, 2, 1}` data, and the only change is the scenario label — proving the strategy is orthogonal to the scenario context and that no scenario-specific strategy variant is needed.

### What to Test & How
- Verify the sum strategy applied in Scenario 5 to `{1, 1, 2, 1}` produces total=5 — accumulate result comparison.
- Verify the Scenario 5 label appears in stdout — exact string check.
- Verify all five Strategy scenarios share the same strategy and data — all produce total=5.
- Verify stdout contains "Strategy Pattern | Scenario 5 | total=5" — stdout capture.
- Verify no dynamic memory allocation occurs — `constexpr std::array` and stack-allocated lambda use no heap.
- Verify the output is flushed to stdout — the `\n` in the cout statement triggers line buffering.

### How the Test Cases Were Developed
TC-01 is the canonical sum-strategy result for the final scenario. TC-02 checks the Scenario 5 label. TC-03 confirms all-five-scenario consistency, which is the terminal cross-scenario check for the Strategy series — if any scenario accidentally used a different strategy, it would produce a different total. TC-04 validates the full output format. TC-05 tests the no-allocation property of the strategy implementation (constexpr array + stack lambda), which confirms the strategy can be applied with zero heap overhead. TC-06 verifies that the `\n` flushes output, confirming the result is observable before process exit.

## Overview
Demonstrates Scenario 5 of the Strategy pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-5.cpp`
- **Pattern:** Strategy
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

### TC-03: All five strategy scenarios share the same sum strategy and data
- **Given:** Five example files each with the same flow array and the same lambda
- **When:** All five are executed
- **Then:** All produce `total=5`

### TC-04: Printed output contains the Scenario 5 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Strategy Pattern | Scenario 5 | total=5`

### TC-05: No dynamic memory allocation occurs
- **Given:** `constexpr std::array` and stack-allocated lambda
- **When:** The program runs
- **Then:** No `new`/`delete` or `malloc`/`free` calls are made

### TC-06: The output is flushed to stdout when the newline character is written
- **Given:** `std::cout << "..." << "\n"`
- **When:** The program terminates
- **Then:** The output line is visible before the process exits (stdout flushed at end)

## Edge Cases
- A cost of -5 on the last step makes the total 0 (cancels the existing sum)
- Providing an initial accumulator of -5 also makes the total 0 with the canonical data
- The strategy lambda can be replaced at compile time with any binary operation taking `int` and `Step`

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Strategy Pattern | Scenario 5 | total=5\n`
- Program exits with return code 0
