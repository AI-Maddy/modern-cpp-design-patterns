# Test Plan: example-4

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 4 of the Expression Template idiom context with the standard `Step`-accumulation pipeline. A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}` is reduced by a stateless lambda via `std::accumulate`, and the `const int total` is printed with a `"Scenario 4"` label. The pipeline is structurally identical to Scenarios 1–3 and confirms the consistency of the accumulation pattern across the scenario family.

### What to Test & How
- Assert `total == 5` for costs `{1, 1, 2, 1}` with initial value `0` (in-process value check).
- Capture stdout and assert the exact string `"Expression Template Idiom | Scenario 4 | total=5"` (stdout capture).
- Verify the `constexpr` array avoids runtime allocation: data lives in the read-only segment and requires no `new` or `malloc`.
- Confirm the lambda does not mutate any external variables: no captured state, no global side effects beyond the returned value.
- Test that replacing `Step{2}` with `Step{4}` changes `total` to `7`, confirming cost sensitivity for the highest-value element.

### How the Test Cases Were Developed
TC-01 is the canonical correctness case. TC-02 validates the Scenario 4 label. TC-03 confirms compile-time data embedding, which avoids runtime allocation consistent with the expression template philosophy of zero-overhead lazy evaluation. TC-04 and TC-05 check lambda purity and the additive identity of the zero initial value. TC-06 introduces a single-element cost change to confirm proportional sensitivity.

## Overview
Demonstrates Scenario 4 of the Expression Template idiom with the standard `Step`-accumulation pipeline and scenario-labeled output.

## Unit Under Test
- **File:** `example-4.cpp`
- **Pattern:** Expression Template Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Accumulation of four steps yields 5
- **Given:** Costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` run from `0`
- **Then:** `total == 5`

### TC-02: Scenario 4 output label is present
- **Given:** Program runs
- **When:** `std::cout` executes
- **Then:** Output is `"Expression Template Idiom | Scenario 4 | total=5\n"`

### TC-03: Constexpr array avoids runtime allocation
- **Given:** `constexpr std::array<Step, 4> flow`
- **When:** Compiled
- **Then:** Array data lives in read-only segment; no `new`/`malloc` involved

### TC-04: Lambda does not mutate accumulator state externally
- **Given:** Lambda operates purely on its arguments
- **When:** Called four times
- **Then:** No external variable is modified; all state change is local to `std::accumulate`'s internal accumulator

### TC-05: `total` is immediately usable after declaration
- **Given:** `const int total = std::accumulate(...)`
- **When:** Next line uses `total` in `std::cout`
- **Then:** Value is available immediately; no lazy evaluation

### TC-06: Changing the largest cost step changes total proportionally
- **Given:** Replacing `Step{2}` with `Step{4}`
- **When:** Accumulated
- **Then:** `total == 7` (increased by 2)

## Edge Cases
- All steps with cost `INT_MIN`: extreme negative total
- One step with very large positive cost: total dominated by that step
- Removing the `Step{2}` element: `total` becomes `3`
- Duplicate costs: order does not matter; result is sum

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Expression Template Idiom | Scenario 4 | total=5\n"`
- `main` returns `0`
