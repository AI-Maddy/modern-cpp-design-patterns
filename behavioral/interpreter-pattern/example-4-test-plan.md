# Test Plan: example-4

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 4 file demonstrates the Interpreter pattern with a focus on the compile-time nature of the terminal list: the `constexpr std::array<Step, 4>` means the terminal expressions are known and fixed at compile time, so the interpreter can be verified to operate on a statically correct input set. The lambda evaluates each terminal by reading `cost` via const reference, ensuring no terminal is altered during interpretation.

### What to Test & How
- Verify the compile-time expression `{1, 1, 2, 1}` is correctly interpreted at runtime to total=5 — accumulate result comparison.
- Verify the `constexpr` array exists in read-only memory — no runtime allocation or mutation occurs for the terminals.
- Verify the lambda reads each terminal by `const Step& s` — no terminal copy is made during evaluation.
- Verify stdout contains "Interpreter Pattern | Scenario 4 | total=5" — stdout capture.
- Verify changing the fourth terminal from cost=1 to cost=2 would raise the total to 6 — sensitivity check.
- Verify Scenario 4's numeric result is consistent with all other scenarios (all print total=5).

### How the Test Cases Were Developed
TC-01 is the canonical interpretation result. TC-02 tests the `constexpr` compile-time property specifically: this scenario emphasises that the terminal list is fixed at compile time, making it appropriate to verify that no heap allocation or runtime initialisation is involved. TC-03 checks that the lambda uses `const Step& s` to avoid terminal copies, which is a correctness property of the evaluation rule. TC-04 checks the Scenario 4 label. TC-05 is a sensitivity test derived from changing the fourth terminal — a one-unit increase in cost=1→cost=2 raises the total by exactly 1. TC-06 confirms cross-scenario consistency.

## Overview
Demonstrates Scenario 4 of the Interpreter pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-4.cpp`
- **Pattern:** Interpreter
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value 0
- **Then:** The computed total equals 5

### TC-02: The array is constexpr and exists in read-only memory
- **Given:** `constexpr std::array<Step, 4> flow{...}`
- **When:** The flow array is accessed
- **Then:** Its contents are fixed at compile time; no runtime allocation is performed

### TC-03: Lambda takes Step by const reference, not by value
- **Given:** The lambda signature `[](int sum, const Step& s)`
- **When:** Each step is processed
- **Then:** No copy of Step is made inside the lambda; `s.cost` is read via reference

### TC-04: Printed output contains the Scenario 4 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Interpreter Pattern | Scenario 4 | total=5`

### TC-05: Changing the fourth step cost from 1 to 2 would raise total to 6
- **Given:** Hypothetical array `{1, 1, 2, 2}`
- **When:** Accumulate runs
- **Then:** Total would be 6, showing each element independently affects the result

### TC-06: Scenario 4 result is identical to all other scenario results for this pattern
- **Given:** All five interpreter example files use the same flow array
- **When:** Each is executed
- **Then:** All print `total=5`

## Edge Cases
- A cost of 0 for any step does not affect the total contributed by other steps
- Iterating over an array of size 0 returns the initial value without calling the lambda
- Negative costs are valid int values and reduce the total

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Interpreter Pattern | Scenario 4 | total=5\n`
- Program exits with return code 0
