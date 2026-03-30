# Test Plan: example-4

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 4 file demonstrates the Template Method pattern with a focus on the data-definition step's compile-time nature: `constexpr std::array<Step, 4>` means step 1 of the template (define data) is resolved at compile time, making the data initialisation instant at runtime and guaranteeing the data values are fixed — the template's first step is a compile-time constant and cannot produce different data across runs.

### What to Test & How
- Verify the template with compile-time data `{1, 1, 2, 1}` produces total=5 — accumulate result comparison.
- Verify the Scenario 4 label appears in stdout — exact string check.
- Verify the `constexpr` data-definition step is resolved at compile time — no runtime allocation for the `flow` array.
- Verify stdout contains "Template Method Pattern | Scenario 4 | total=5" — stdout capture.
- Verify the print step (step 3) always formats as `<Pattern> | <Scenario> | total=<N>` with ` | ` separators.
- Verify the template result is independent of memory layout — the total is 5 regardless of how the array is laid out in memory.

### How the Test Cases Were Developed
TC-01 is the canonical template result. TC-02 checks the Scenario 4 label. TC-03 tests the compile-time data-definition step: `constexpr` removes any runtime data-initialisation overhead and makes step 1 verifiable statically. TC-04 validates the full output format. TC-05 verifies the print step's exact format string with ` | ` separators, which is the observable output contract of the template. TC-06 confirms the total is independent of memory address, which is a correctness property of the contiguous-memory iterator approach used in step 2.

## Overview
Demonstrates Scenario 4 of the Template Method pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-4.cpp`
- **Pattern:** Template Method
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

### TC-03: The template's data-definition step uses constexpr for compile-time initialization
- **Given:** `constexpr std::array<Step, 4> flow{...}`
- **When:** Compiled
- **Then:** The compiler initialises the array at compile time; runtime data step is instant

### TC-04: Printed output contains the Scenario 4 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Template Method Pattern | Scenario 4 | total=5`

### TC-05: The print step always outputs the pattern name, scenario label, and total separated by ` | `
- **Given:** The cout statement format
- **When:** The line is printed
- **Then:** The three fields are separated by ` | ` with no extra whitespace

### TC-06: The sum produced by the template is independent of how the Steps are physically ordered in memory
- **Given:** Contiguous memory layout of std::array
- **When:** Accumulate runs
- **Then:** The total is 5 regardless of how the compiler lays out the array

## Edge Cases
- The template method produces exactly one line of output to stdout
- A flow array of all-zero costs would produce `total=0`
- Removing the cost field from Step would require updating the algorithm step of the template

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Template Method Pattern | Scenario 4 | total=5\n`
- Program exits with return code 0
