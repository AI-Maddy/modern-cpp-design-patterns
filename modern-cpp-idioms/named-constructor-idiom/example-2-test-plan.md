# Test Plan: example-2

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 2 of the Named Constructor idiom context using the same `Step`-accumulation pipeline as Scenario 1, distinguished only by its `"Scenario 2"` stdout label. The `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}` is folded left-to-right by a pure stateless lambda, and the partial sums `1, 2, 4, 5` are produced in order before the final `const int total` is printed.

### What to Test & How
- Assert `total == 5` for the canonical cost array with initial accumulator `0` (in-process value check).
- Capture stdout and assert the exact string `"Named Constructor Idiom | Scenario 2 | total=5"` (stdout capture).
- Verify the lambda is a stateless binary functor: calling it with the same arguments always returns the same value (purity check).
- Trace partial sums `1, 2, 4, 5` to confirm the left-to-right traversal order of `std::accumulate`.
- Confirm Scenarios 1 and 2 produce equal totals from the same cost data (cross-scenario consistency check).

### How the Test Cases Were Developed
TC-01 is the canonical correctness case shared across all five scenarios. TC-02 tests the `"Scenario 2"` label to detect accidental label collisions. TC-03 verifies lambda purity since an impure lambda could accumulate state across calls and corrupt the result. TC-04 traces the four sequential partial sums, providing step-level visibility into the accumulation. TC-05 probes `Step` default construction as an edge case, and TC-06 confirms cross-scenario equality.

## Overview
Demonstrates Scenario 2 of the Named Constructor idiom using the standard Step-accumulation pattern with a Scenario-2-labeled output line.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** Named Constructor Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Default four-step array totals 5
- **Given:** `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** Accumulated from `0`
- **Then:** `total == 5`

### TC-02: Scenario 2 label in stdout
- **Given:** Program completes
- **When:** Output printed
- **Then:** stdout is `"Named Constructor Idiom | Scenario 2 | total=5\n"`

### TC-03: Lambda is a stateless binary functor
- **Given:** Empty capture `[]`
- **When:** Called repeatedly
- **Then:** Produces identical results for identical inputs; no mutable state

### TC-04: `std::accumulate` respects the traversal order
- **Given:** Steps in order `1, 1, 2, 1`
- **When:** Accumulated left to right
- **Then:** Partial sums `1, 2, 4, 5`

### TC-05: `Step` is default-constructible (hypothetical)
- **Given:** `Step{}`
- **When:** Constructed without explicit cost
- **Then:** `step.cost` is zero-initialised only if explicitly initialised; aggregate default initialisation depends on context

### TC-06: Scenario 2 and Scenario 1 produce equal totals
- **Given:** Same cost arrays in both files
- **When:** Run
- **Then:** Both output `total=5`

## Edge Cases
- Steps with mixed sign costs: total can be zero
- Large step count: `std::accumulate` is O(n)
- Using `std::reduce` instead of `std::accumulate`: would also give `5` for positive costs
- Printing to stderr instead of stdout: test infrastructure must capture correct stream

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Named Constructor Idiom | Scenario 2 | total=5\n"`
- `main` returns `0`
