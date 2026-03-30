# Test Plan: example-5

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 5 file is the final Memento pattern demonstration, confirming that the `<numeric>`-based restoration mechanism (`std::accumulate`) is the sole dependency for replaying the four cost mementos, and that the output is exactly one newline-terminated line — a clean, side-effect-free restoration that leaves no additional output artifacts.

### What to Test & How
- Verify restoring all four cost mementos produces total=5 — accumulate result comparison.
- Verify the Scenario 5 label appears in stdout — exact string check.
- Verify all five Memento scenarios are consistent — all produce total=5, only labels differ.
- Verify stdout contains "Memento Pattern | Scenario 5 | total=5" — stdout capture.
- Verify `#include <numeric>` is the required header — compilation confirms `std::accumulate` is available.
- Verify stdout contains exactly one line with no extra blank lines or extra characters.

### How the Test Cases Were Developed
TC-01 is the canonical restoration result. TC-02 checks the Scenario 5 label. TC-03 was developed to confirm cross-scenario consistency: since the Memento pattern stores and restores the same data in all five examples, they must all produce the same total. TC-04 validates the complete output format. TC-05 tests the `<numeric>` header dependency — the Memento restoration mechanism (`std::accumulate`) requires this specific include. TC-06 verifies the stdout output completeness: exactly one line means the restoration produces no spurious output, which is important for the Memento pattern's clean restore guarantee.

## Overview
Demonstrates Scenario 5 of the Memento pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-5.cpp`
- **Pattern:** Memento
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

### TC-03: Example-5 is the last scenario and confirms pattern consistency
- **Given:** All five memento example files
- **When:** Each is compiled and run
- **Then:** All produce `total=5`; only the scenario label differs

### TC-04: Printed output contains the Scenario 5 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Memento Pattern | Scenario 5 | total=5`

### TC-05: The `<numeric>` header provides `std::accumulate`
- **Given:** `#include <numeric>` is present
- **When:** The code is compiled
- **Then:** `std::accumulate` resolves without a linker or include error

### TC-06: The output does not contain extraneous characters or extra lines
- **Given:** The cout statement prints one line followed by `\n`
- **When:** The full program output is captured
- **Then:** Exactly one line is printed and the output ends after the newline

## Edge Cases
- Costs that sum to 0 produce `total=0` in the label
- A flow array of size 1 produces `total` equal to that single step's cost
- Costs of exactly INT_MAX would overflow and must be avoided in production

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Memento Pattern | Scenario 5 | total=5\n`
- Program exits with return code 0
