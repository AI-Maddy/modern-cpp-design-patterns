# Test Plan: example-4.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
Scenario 4 applies the Singleton concept to a step-cost pipeline: the single `std::accumulate` call over a `constexpr` four-element `Step` array represents the one authoritative pass through the singleton's managed product set, producing a uniquely determined total. The "Scenario 4" label marks this concrete singleton context, and the `constexpr` qualifier on the array reinforces immutability — the singleton's product catalogue cannot be altered by any caller.

### What to Test & How
- Accumulation total: assert `std::accumulate` over `{1, 1, 2, 1}` from seed `0` returns `5`.
- Output label: assert stdout matches exactly `Singleton Pattern | Scenario 4 | total=5`.
- Peak-cost element: read `flow[2].cost` and assert it is `2`, confirming it is the strictly highest individual cost.
- Removing the peak-cost step: accumulate `{Step{1}, Step{1}, Step{1}}` (without the cost-2 step) and assert total is `3`.
- Seed shift: call `std::accumulate` with seed `100` over `{1, 1, 2, 1}` and assert total is `105`.
- Exit code: assert the process exits with code `0`.

### How the Test Cases Were Developed
TC-01 and TC-02 are the baseline regression tests from `main`. TC-03 isolates the peak-cost element at index 2 by direct inspection, since it is the element that differentiates the cost distribution from an all-unit array. TC-04 removes the peak-cost step to measure its exact contribution: without it, the total drops from `5` to `3`, a delta of `2`. TC-05 uses a non-zero seed to verify that the `std::accumulate` API correctly adds the seed as a starting offset rather than ignoring it. TC-06 checks process exit status as the final integration-level assertion.

## Overview
Demonstrates the Singleton pattern (Scenario 4) by accumulating `Step` costs via `std::accumulate` and printing the labeled total. This is the fourth scenario in the singleton pattern example set.

## Unit Under Test
- **File:** `example-4.cpp`
- **Pattern:** Singleton
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Default input produces total of 5
- **Given:** Array `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` runs with initial `0`
- **Then:** `total` equals `5`

### TC-02: Output is labelled "Scenario 4"
- **Given:** Unmodified program
- **When:** `main` runs to completion
- **Then:** Stdout is `Singleton Pattern | Scenario 4 | total=5`

### TC-03: Step at index 2 has the highest cost in the default array
- **Given:** Array `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** All `cost` values are compared
- **Then:** `flow[2].cost` (`2`) is strictly greater than all others (`1`)

### TC-04: Removing the highest-cost step reduces total from 5 to 3
- **Given:** Array `{Step{1}, Step{1}, Step{1}}` (three elements, no cost-2 step)
- **When:** Accumulation runs
- **Then:** Total equals `3`

### TC-05: Accumulator seed value shifts result uniformly
- **Given:** Initial seed `100` and costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` with seed `100` runs
- **Then:** Total equals `105`

### TC-06: Program exits cleanly with return code 0
- **Given:** Normal execution
- **When:** Process exits
- **Then:** Exit code is `0`

## Edge Cases
- All zero costs — total is `0`
- Single-element array — boundary accumulation
- One negative cost — signed arithmetic is correct
- All costs equal to large value — `int` overflow risk
- Non-`constexpr` array used — runtime initialization must also produce correct total

## Expected Outputs / Assertions
- Program exits with return code `0`
- Stdout contains exactly: `Singleton Pattern | Scenario 4 | total=5`
- `total` equals `5` for the default `{1, 1, 2, 1}` input
