# Test Plan: example-5

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 5 file is the final Mediator pattern demonstration, confirming that the mediator mechanism (lambda + `std::accumulate`) is consistent across all five scenarios: each of the five participant sets `{1, 1, 2, 1}` is mediated in exactly the same way, and only the scenario label in the output string changes — proving the mediator is not scenario-specific and generalises cleanly across repeated use.

### What to Test & How
- Verify the mediator coordinates `{1, 1, 2, 1}` to total=5 — accumulate result comparison.
- Verify the Scenario 5 label appears in stdout — exact string check.
- Verify all five Mediator scenarios are consistent — all produce total=5, differing only in label.
- Verify stdout contains "Mediator Pattern | Scenario 5 | total=5" — stdout capture.
- Verify the `#include <numeric>` header provides `std::accumulate` — compilation without include error.
- Verify all participant costs are positive integers, making the mediated total a positive non-zero value.

### How the Test Cases Were Developed
TC-01 is the canonical mediation result. TC-02 checks the Scenario 5 label as the series terminus. TC-03 was designed to confirm cross-scenario consistency: since all five mediator examples share the same lambda and flow array, they should all produce total=5 — a regression in any one would be caught by running all five. TC-04 validates the complete output format. TC-05 tests the `<numeric>` include dependency, which is required for `std::accumulate` to be available. TC-06 verifies the positivity of all costs, which confirms the mediated total is positive and non-zero by construction.

## Overview
Demonstrates Scenario 5 of the Mediator pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-5.cpp`
- **Pattern:** Mediator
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

### TC-03: Scenario 5 is the last example; its logic is identical to examples 1-4
- **Given:** All five mediator example files
- **When:** Each is compiled and run
- **Then:** All produce `total=5`; only the scenario label differs

### TC-04: Printed output contains the Scenario 5 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Mediator Pattern | Scenario 5 | total=5`

### TC-05: The `#include <numeric>` header is required for `std::accumulate`
- **Given:** The source file includes `<numeric>`
- **When:** The code is compiled
- **Then:** `std::accumulate` is resolved without error

### TC-06: Cost values in the array are positive, making total positive and non-zero
- **Given:** Costs `{1, 1, 2, 1}` are all positive integers
- **When:** They are summed
- **Then:** Total is 5, which is positive and non-zero

## Edge Cases
- All zero-cost steps produce total=0
- A one-element array with cost=5 gives total=5 (same as the canonical result)
- The `std::accumulate` algorithm is O(N) in the number of steps

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Mediator Pattern | Scenario 5 | total=5\n`
- Program exits with return code 0
