# Test Plan: example-1

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 1 of the Rule of Five idiom context by accumulating `Step::cost` values from a `constexpr std::array<Step, 4>`. The `Step` struct satisfies the Rule of Five trivially: it has no user-defined special members, so the compiler generates all five (destructor, copy constructor, copy assignment, move constructor, move assignment) as trivial implementations. The result is a `const int total` printed with a `"Scenario 1"` label.

### What to Test & How
- Assert `total == 5` for `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial value `0` (in-process value check).
- Capture stdout and assert the exact string `"Rule Of Five Idiom | Scenario 1 | total=5"` (stdout capture).
- Verify `Step` satisfies the Rule of Five trivially: all five compiler-generated special member functions are trivial (type trait checks).
- Confirm the lambda is invoked exactly four times for a four-element array (iteration count check).
- Verify the running total is monotonically increasing since all step costs are positive.

### How the Test Cases Were Developed
TC-01 is the canonical correctness case. TC-02 validates the Scenario 1 label. TC-03 focuses on the Rule-of-Five compliance of `Step` itself — specifically that all five special members are compiler-generated and trivial. TC-04 confirms full range coverage by counting lambda invocations. TC-05 and TC-06 probe `const int total` as the sole computed output variable and the monotonically increasing property of the partial sums.

## Overview
Demonstrates Scenario 1 of the Rule of Five idiom by accumulating `Step::cost` values from a constexpr array and printing a labeled total.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Rule of Five Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Accumulation gives total=5
- **Given:** `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` with initial `0`
- **Then:** `total == 5`

### TC-02: Scenario 1 label in output
- **Given:** Normal execution
- **When:** cout runs
- **Then:** stdout is `"Rule Of Five Idiom | Scenario 1 | total=5\n"`

### TC-03: `Step` satisfies Rule of Five trivially (no user-defined special members)
- **Given:** `struct Step { int cost; }`
- **When:** Compiler generates special members
- **Then:** All five special member functions (destructor, copy-ctor, copy-assign, move-ctor, move-assign) are compiler-generated and trivial

### TC-04: Lambda invoked exactly four times
- **Given:** Four-element array
- **When:** `std::accumulate` traverses it
- **Then:** Lambda called four times

### TC-05: `const int total` is the only output variable
- **Given:** Code structure
- **When:** Analysed
- **Then:** Only `total` is computed and printed; no intermediate variables needed

### TC-06: Running total is monotonically increasing
- **Given:** All step costs > 0
- **When:** Accumulated
- **Then:** Running total after each step is greater than before

## Edge Cases
- One `Step` with cost `-5` and rest `+1`: total may go negative
- Large cost `INT_MAX - 4`: adding remaining steps causes overflow
- `Step` copy during lambda invocation: in this code `const Step&` avoids copies
- Empty flow array: total equals initial value `0`

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Rule Of Five Idiom | Scenario 1 | total=5\n"`
- `main` returns `0`
