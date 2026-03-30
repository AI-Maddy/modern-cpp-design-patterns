# Test Plan: example-4

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 4 file illustrates the Chain of Responsibility pattern through a four-link cost chain: each `Step` struct is one handler, and `std::accumulate` implements the chain traversal by applying the lambda left-to-right, passing the accumulated total from handler to handler with intermediate sums of 0→1→2→4→5.

### What to Test & How
- Verify the full chain `{1, 1, 2, 1}` accumulates to total=5 — direct comparison of result.
- Verify `Step` struct stores its cost as a plain int accessible via aggregate initialization — construct `Step{3}` and assert `s.cost == 3`.
- Verify `std::accumulate` processes handlers left-to-right — confirm the intermediate sums 0→1→2→4→5 match the sequence.
- Verify stdout contains "Chain Of Responsibility Pattern | Scenario 4 | total=5" — stdout capture.
- Verify the program compiles and exits cleanly with code 0 for the given cost data.
- Verify Scenario 4 label distinguishes this file's output from Scenario 3 — compare stdout strings from both files.

### How the Test Cases Were Developed
TC-01 is derived from the `{1, 1, 2, 1}` data as the canonical chain result. TC-02 tests the `Step` struct's aggregate type contract independently of accumulation, because a broken cost field would invalidate every other test. TC-03 traces intermediate sums to confirm left-to-right chain ordering — if the accumulator were applied right-to-left the intermediate sums would differ. TC-04 verifies the exact Scenario 4 label. TC-05 ensures no overflow or undefined behaviour for the given small positive costs. TC-06 was added to confirm the scenario label is the only difference from Scenario 3, since both files share identical logic.

## Overview
Demonstrates Scenario 4 of the Chain of Responsibility pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-4.cpp`
- **Pattern:** Chain of Responsibility
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value 0 and the cost-summing lambda
- **Then:** The computed total equals 5

### TC-02: Step struct stores cost as a plain int member
- **Given:** `Step s{3}`
- **When:** `s.cost` is read
- **Then:** The value is 3, confirming direct aggregate initialization

### TC-03: std::accumulate processes elements left-to-right
- **Given:** Flow `{1, 1, 2, 1}`
- **When:** Accumulation runs with initial=0
- **Then:** Intermediate sums are 0→1→2→4→5 in that order

### TC-04: Printed output contains the Scenario 4 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Chain Of Responsibility Pattern | Scenario 4 | total=5`

### TC-05: Program compiles and runs with no undefined behaviour for given inputs
- **Given:** Costs are small positive integers
- **When:** The accumulation completes
- **Then:** No overflow, no out-of-bounds access, exit code 0

### TC-06: Different scenario label distinguishes this file from example-3
- **Given:** Both example-3.cpp and example-4.cpp share identical logic
- **When:** Both are run
- **Then:** Their stdout lines differ only in the scenario number (3 vs 4)

## Edge Cases
- All costs set to INT_MAX would cause integer overflow; the test confirms this is not the case in the given data
- Empty array (size 0) would return the initial accumulator value (0)
- Step with negative cost (e.g., cost=-1) reduces the running total below zero

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Chain Of Responsibility Pattern | Scenario 4 | total=5\n`
- Program exits with return code 0
