# Test Plan: example-4

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 4 of the Rule of Zero idiom context with the standard `Step`-accumulation pipeline, labelled `"Scenario 4"`. The `Step` struct has a trivially copy-constructible and trivially copy-assignable type — `std::is_trivially_copy_constructible<Step>::value == true` and `std::is_trivially_copy_assignable<Step>::value == true` — and no explicit `delete`, `new`, or `malloc` appears in the source, confirming full adherence to the Rule of Zero's no-manual-memory philosophy.

### What to Test & How
- Assert `total == 5` for costs `{1, 1, 2, 1}` with initial value `0` (in-process value check).
- Capture stdout and assert the exact string `"Rule Of Zero Idiom | Scenario 4 | total=5"` (stdout capture).
- Verify `Step`'s trivial copy-constructibility: `std::is_trivially_copy_constructible<Step>::value == true` (type trait check).
- Verify `Step`'s trivial copy-assignability: `std::is_trivially_copy_assignable<Step>::value == true` (type trait check).
- Confirm no explicit heap operations appear in the source: zero `delete`, `new`, or `malloc` (static code inspection).

### How the Test Cases Were Developed
TC-01 is the canonical correctness case. TC-02 validates the Scenario 4 label. TC-03 and TC-04 test `Step`'s trivial copy-construction and copy-assignment properties — the central Rule-of-Zero compliance checks. TC-05 confirms zero heap operations. TC-06 establishes cross-scenario consistency between Scenarios 4 and 5.

## Overview
Demonstrates Scenario 4 of the Rule of Zero idiom using the Step-accumulation pattern with a Scenario-4-labeled stdout output.

## Unit Under Test
- **File:** `example-4.cpp`
- **Pattern:** Rule of Zero Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Total equals 5 for {1,1,2,1}
- **Given:** Constexpr array
- **When:** `std::accumulate` with initial `0`
- **Then:** `total == 5`

### TC-02: Scenario 4 label printed
- **Given:** Normal execution
- **When:** cout line runs
- **Then:** stdout is `"Rule Of Zero Idiom | Scenario 4 | total=5\n"`

### TC-03: `Step` copy-constructor is trivial (compiler-generated)
- **Given:** `struct Step { int cost; }`
- **When:** `std::is_trivially_copy_constructible<Step>::value` evaluated
- **Then:** `true`

### TC-04: `Step` copy-assignment is trivial
- **Given:** Same struct
- **When:** `std::is_trivially_copy_assignable<Step>::value` evaluated
- **Then:** `true`

### TC-05: No explicit `delete`, `new`, or `malloc` in the source
- **Given:** Source code inspection
- **When:** Searched for heap operations
- **Then:** None found; all memory is on the stack

### TC-06: Scenarios 4 and 5 have the same computation
- **Given:** Both files use `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** Run
- **Then:** Both output `total=5`

## Edge Cases
- Replacing `Step{2}` with `Step{-2}`: total becomes `1`
- Costs `{3, 1, 0, 1}`: total `5`; same result from different distribution
- Compiler optimisation `-O3`: may constant-fold result; output still `5`
- Pipe stdout to `wc -c`: measures exact byte count of the output line

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Rule Of Zero Idiom | Scenario 4 | total=5\n"`
- `main` returns `0`
