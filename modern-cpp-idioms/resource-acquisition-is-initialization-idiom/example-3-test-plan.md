# Test Plan: example-3

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 3 of the RAII idiom context by accumulating four `Step::cost` values and printing the result with a `"Scenario 3"` label. The initial accumulator value `0` is the additive identity, so the result equals the true sum of all costs. All integer values are well within the `int` range, meaning no overflow or undefined behaviour occurs — consistent with RAII's guarantee of well-defined resource lifecycle.

### What to Test & How
- Assert `total == 5` for the canonical `{1, 1, 2, 1}` cost array with initial value `0` (in-process value check).
- Capture stdout and assert the exact string `"Resource Acquisition Is Initialization Idiom | Scenario 3 | total=5"` (stdout capture).
- Verify the additive identity: `0` as the initial value means the result equals the sum of costs exactly.
- Confirm no undefined behaviour: all cost values are well within `int` range, so no overflow occurs.
- Verify the lambda accesses only `s.cost` — no other members are read, confirming minimal coupling to the `Step` type.

### How the Test Cases Were Developed
TC-01 is the canonical correctness case. TC-02 validates the Scenario 3 label. TC-03 tests the additive identity property of the initial value `0`. TC-04 confirms absence of undefined behaviour by checking that all values are bounded. TC-05 tests `cost`-member exclusivity in the lambda. TC-06 checks that no stderr output is produced (no error paths exist in the code).

## Overview
Demonstrates Scenario 3 of the RAII idiom using the Step-cost accumulation pipeline and a Scenario-3-labeled output line.

## Unit Under Test
- **File:** `example-3.cpp`
- **Pattern:** Resource Acquisition Is Initialization (RAII) Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Total of {1,1,2,1} is 5
- **Given:** Standard four-step array
- **When:** `std::accumulate` called
- **Then:** `total == 5`

### TC-02: Correct Scenario 3 label
- **Given:** Normal execution
- **When:** Output printed
- **Then:** stdout is `"Resource Acquisition Is Initialization Idiom | Scenario 3 | total=5\n"`

### TC-03: Accumulator initial value of 0 is the additive identity
- **Given:** Accumulation starting at `0`
- **When:** Four steps processed
- **Then:** Result equals sum of all costs

### TC-04: No undefined behaviour in the accumulation
- **Given:** All integer values well within `int` range
- **When:** Accumulated
- **Then:** No overflow, no undefined behaviour

### TC-05: Lambda accesses only `cost` member
- **Given:** `struct Step { int cost; }`
- **When:** Lambda reads `s.cost`
- **Then:** No other members accessed; minimal coupling

### TC-06: Program does not print to stderr
- **Given:** No error-handling paths
- **When:** Executed
- **Then:** Only stdout has output

## Edge Cases
- Replace `Step{2}` with `Step{-2}`: total becomes `1`
- All steps `Step{0}`: total is `0`
- One step `Step{100}` and rest `Step{0}`: total is `100`
- Adding `Step{0}` to the end: total unchanged

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Resource Acquisition Is Initialization Idiom | Scenario 3 | total=5\n"`
- `main` returns `0`
