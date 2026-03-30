# Test Plan: example-2

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 2 of the Pimpl idiom context with the same `Step`-accumulation pipeline, labelled `"Scenario 2"`. The accumulation traces four intermediate partial sums `0→1→2→4→5`, corresponding to the sequential addition of each `Step`'s cost. This step-by-step progression illustrates how the pipeline builds the final result incrementally, analogous to how a Pimpl implementation accumulates state internally.

### What to Test & How
- Assert `total == 5` for costs `{1, 1, 2, 1}` with initial value `0` (in-process value check).
- Capture stdout and assert the exact string `"Pimpl Idiom | Scenario 2 | total=5"` (stdout capture).
- Verify `Step{2}` aggregate initialisation: `step.cost == 2` after `Step{2}` construction (struct member check).
- Trace the four intermediate partial sums: after step 1 → `1`, after step 2 → `2`, after step 3 → `4`, after step 4 → `5`.
- Confirm the running sum after the second element specifically is `2` (as distinct from the third which is `4`).

### How the Test Cases Were Developed
TC-01 is the canonical correctness case. TC-02 validates the Scenario 2 label. TC-03 tests aggregate initialisation. TC-04 through TC-06 trace the three intermediate partial sums after elements 2, 3, and 4 respectively, providing fine-grained step-level coverage that would detect an off-by-one error or a skipped element in the accumulation loop.

## Overview
Demonstrates Scenario 2 of the Pimpl idiom using the Step-cost accumulation pattern with a Scenario-2-labeled stdout output.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** Pimpl Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Total for {1,1,2,1} is 5
- **Given:** Standard constexpr array
- **When:** `std::accumulate` with initial `0`
- **Then:** `total == 5`

### TC-02: Scenario 2 label in output
- **Given:** Program runs
- **When:** cout line executes
- **Then:** stdout is `"Pimpl Idiom | Scenario 2 | total=5\n"`

### TC-03: `Step` aggregate initialization sets `cost` directly
- **Given:** `Step{2}`
- **When:** `step.cost` read
- **Then:** Returns `2`

### TC-04: Running sum after second element is 2
- **Given:** Steps `{1, 1, ...}`
- **When:** After two iterations
- **Then:** Partial sum is `2`

### TC-05: Running sum after third element is 4
- **Given:** Steps `{1, 1, 2, ...}`
- **When:** After third iteration
- **Then:** Partial sum is `4`

### TC-06: Running sum after fourth element is 5
- **Given:** Steps `{1, 1, 2, 1}`
- **When:** After fourth iteration
- **Then:** Final sum is `5`

## Edge Cases
- Single step array: total equals that step's cost
- Array of identical costs: total equals `n * cost`
- Overflow test: `INT_MAX / 4 * 5` would overflow
- Zero initial value: default addition identity

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Pimpl Idiom | Scenario 2 | total=5\n"`
- `main` returns `0`
