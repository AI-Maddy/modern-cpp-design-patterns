# Test Plan: example-3

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 3 of the Rule of Five idiom context by accumulating `Step::cost` values and printing the total with a `"Scenario 3"` label. The `Step` struct can be used in a `constexpr` context because it satisfies the LiteralType requirement and all its special members are trivial. The lambda closure object has no heap allocation and lives entirely on the stack, consistent with the Rule of Zero/Five principle of no manual memory management.

### What to Test & How
- Assert `total == 5` for `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial value `0` (in-process value check).
- Capture stdout and assert the exact string `"Rule Of Five Idiom | Scenario 3 | total=5"` (stdout capture).
- Verify `Step` can be used in `constexpr` context: the `constexpr std::array<Step, 4>` declaration compiles without error.
- Confirm the lambda closure has no heap allocation: it is stack-resident with an empty capture list.
- Verify the output uses integer arithmetic: `total == 5` is exact with no floating-point rounding.

### How the Test Cases Were Developed
TC-01 is the canonical correctness case. TC-02 validates the Scenario 3 label. TC-03 tests `Step`'s `constexpr` usability, a property that depends on all five special members being trivial. TC-04 confirms the lambda closure is stack-only. TC-05 checks stdout-only output with no side effects. TC-06 uses `std::accumulate` with integer types to confirm exact arithmetic.

## Overview
Demonstrates Scenario 3 of the Rule of Five idiom through the Step-accumulation pipeline with a Scenario-3-labeled total.

## Unit Under Test
- **File:** `example-3.cpp`
- **Pattern:** Rule of Five Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Accumulation of {1,1,2,1} is 5
- **Given:** Standard constexpr array
- **When:** `std::accumulate` called
- **Then:** `total == 5`

### TC-02: Scenario 3 label correct
- **Given:** Normal execution
- **When:** cout executes
- **Then:** stdout is `"Rule Of Five Idiom | Scenario 3 | total=5\n"`

### TC-03: `Step` can be used in a constexpr context
- **Given:** `constexpr std::array<Step, 4> flow`
- **When:** Compiled
- **Then:** `Step` satisfies constexpr requirements; no runtime initialisation

### TC-04: Lambda closure object is lightweight
- **Given:** Empty capture `[]`
- **When:** Constructed
- **Then:** No heap allocation; closure stored on the stack

### TC-05: No side effects outside of stdout
- **Given:** No global variables or file I/O
- **When:** Program runs
- **Then:** Only observable effect is writing to stdout

### TC-06: `std::accumulate` with int type avoids floating-point drift
- **Given:** All costs are integers
- **When:** Accumulated as `int`
- **Then:** Exact result `5`; no floating-point rounding

## Edge Cases
- Costs `{2, 2, 2, 2}`: total `8`; confirms doubling
- Costs `{0, 0, 0, 0}`: total `0`
- Costs `{5}` (single element): total `5`
- Negative cost `{-5, 5, 3, 2}`: total `5`

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Rule Of Five Idiom | Scenario 3 | total=5\n"`
- `main` returns `0`
