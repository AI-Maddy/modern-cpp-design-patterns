# Test Plan: example-5

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 5 of the Pimpl idiom context — the final entry in the five-scenario family — accumulating four `Step::cost` values and printing the total with a `"Scenario 5"` label. The lambda closure type has size `1` (empty type in practice) because it captures nothing, and the `Step` fields are accessible as plain member variables with no overhead from virtual dispatch or pointer indirection — unlike a typical Pimpl class which adds one level of indirection.

### What to Test & How
- Assert `total == 5` for `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial value `0` (in-process value check).
- Capture stdout and assert the exact string `"Pimpl Idiom | Scenario 5 | total=5"` (stdout capture).
- Verify `Step{2}.cost == 2`: direct member access with no indirection or overhead.
- Confirm the lambda closure captures nothing: its size is the minimal `1` byte (empty type property).
- Verify cross-scenario consistency: all five Pimpl Idiom examples produce `total=5` with only the scenario label differing.

### How the Test Cases Were Developed
TC-01 is the canonical correctness case. TC-02 validates the Scenario 5 label. TC-03 tests `Step` member accessibility without indirection. TC-04 probes the empty-type property of the lambda closure. TC-05 confirms the single-return-point structure of `main`. TC-06 establishes cross-scenario regression coverage for the full five-scenario family.

## Overview
Demonstrates Scenario 5 of the Pimpl idiom with the Step-accumulation pattern and a Scenario-5-labeled stdout output.

## Unit Under Test
- **File:** `example-5.cpp`
- **Pattern:** Pimpl Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Total equals 5 for {1,1,2,1}
- **Given:** Constexpr four-step array
- **When:** Accumulated from initial `0`
- **Then:** `total == 5`

### TC-02: Scenario 5 label in output
- **Given:** Normal execution
- **When:** `std::cout` line runs
- **Then:** stdout is `"Pimpl Idiom | Scenario 5 | total=5\n"`

### TC-03: `Step` fields are accessible as plain member variables
- **Given:** `Step{2}.cost`
- **When:** Accessed
- **Then:** Returns `2` with no overhead

### TC-04: Lambda captures nothing and is not a closure object with state
- **Given:** `[]` capture list
- **When:** Used
- **Then:** Lambda size is `1` byte (empty type); no closure data

### TC-05: `main` has a well-defined single return point
- **Given:** Single `return 0` at end of `main`
- **When:** Executed
- **Then:** All destructors called before returning; no dangling references

### TC-06: All five Pimpl Idiom examples have identical logic except label
- **Given:** Diff of example-1 through example-5
- **When:** Compared
- **Then:** Only `"Scenario N"` substring differs; all other code is identical

## Edge Cases
- Zero-cost all steps: total is `0`
- Single step of cost `5`: total is `5`
- Costs `{-1, -1, -2, -1}`: total is `-5`
- Costs `{0, 0, 0, 5}`: total is `5`

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Pimpl Idiom | Scenario 5 | total=5\n"`
- `main` returns `0`
