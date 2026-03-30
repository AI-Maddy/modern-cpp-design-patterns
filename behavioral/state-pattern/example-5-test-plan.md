# Test Plan: example-5

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 5 file is the final State pattern demonstration and highlights the output format guarantee: regardless of the accumulated total value, the State pattern's output always follows the structure `<Pattern> | <Scenario> | total=<N>` with exactly one trailing newline — the fixed output template ensures the state-accumulation result is always presented in a well-defined format.

### What to Test & How
- Verify the five-scenario-final state accumulation of `{1, 1, 2, 1}` produces total=5 — accumulate result comparison.
- Verify the Scenario 5 label appears in stdout — exact string check.
- Verify all five State scenarios are consistent — all produce total=5, differing only in scenario label.
- Verify stdout contains "State Pattern | Scenario 5 | total=5" — stdout capture.
- Verify the program compiles without warnings under `-std=c++17` or later — compilation sanity.
- Verify the total is printed as decimal — the value 5 appears as '5', not "0x5" or "05".

### How the Test Cases Were Developed
TC-01 is the canonical state accumulation result. TC-02 checks the Scenario 5 label. TC-03 confirms cross-scenario consistency across all five State examples. TC-04 validates the complete output format. TC-05 tests compilation compatibility with modern C++ to confirm the lambda and `std::accumulate` usage is standard-conforming. TC-06 checks the decimal output format of `total` — `std::cout` prints integers in base-10 by default, so this confirms no base-manipulation occurs between the accumulate result and the output.

## Overview
Demonstrates Scenario 5 of the State pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-5.cpp`
- **Pattern:** State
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

### TC-03: Example-5 completes the set of five scenarios for the state pattern
- **Given:** Five example files for the state pattern
- **When:** All are executed
- **Then:** All produce `total=5` and only the scenario number differs

### TC-04: Printed output contains the Scenario 5 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `State Pattern | Scenario 5 | total=5`

### TC-05: Program compiles with `-std=c++17` or later without warnings
- **Given:** The use of `std::accumulate` and a lambda
- **When:** The file is compiled with a modern C++ standard
- **Then:** No compilation errors or warnings are produced

### TC-06: The total printed is decimal, not hexadecimal or octal
- **Given:** `std::cout << "..." << total << "\n"`
- **When:** `total == 5`
- **Then:** The character '5' is printed, not "0x5" or "05"

## Edge Cases
- Costs that make the total negative are valid; `total` would show a negative number
- A flow with a single step of cost=5 produces the same numeric output
- Costs summing to zero produce `total=0` in the output label

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `State Pattern | Scenario 5 | total=5\n`
- Program exits with return code 0
