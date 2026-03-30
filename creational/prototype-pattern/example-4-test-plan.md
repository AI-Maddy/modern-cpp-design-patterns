# Test Plan: example-4.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
Scenario 4 applies the Prototype pattern to a four-element `Step` array, where each `Step` is a trivially copyable aggregate that can be cloned to produce independent prototypes carrying the same `cost` value. The `std::accumulate` client sums the costs of the four steps and prints the total under the "Scenario 4" label. The prototype isolation property — that modifying a clone does not affect the source — is what makes this type suitable as a reusable product template.

### What to Test & How
- Accumulation total: assert `std::accumulate` over `{1, 1, 2, 1}` from `0` returns `5`.
- Output format: assert stdout matches exactly `Prototype Pattern | Scenario 4 | total=5`.
- Index-2 cost dominance: read `flow[2].cost` and confirm it is `2`, the maximum individual cost.
- Doubled-cost scaling: supply `{Step{2}, Step{2}, Step{4}, Step{2}}` (each cost doubled) and assert total is `10`.
- Clone independence: copy `Step{3}` to a clone, modify clone's `cost` to `99`, and assert the original's `cost` is still `3`.
- Exit code: assert the process exits with code `0`.

### How the Test Cases Were Developed
TC-01 and TC-02 are derived from the `main` sequence and form the baseline regression tests. TC-03 inspects the index-2 element specifically because its cost `2` is the only non-unit value and therefore the element most likely to reveal an initialisation error. TC-04 doubles all costs to verify linear scaling — if the accumulation visits all four elements exactly once, the total must be exactly double the original. TC-05 tests clone independence with a direct `Step` copy, which is the core Prototype correctness property and is independent of the array context. TC-06 checks clean process termination as the integration-level health indicator.

## Overview
Demonstrates the Prototype pattern (Scenario 4) by summing the `cost` fields of a fixed four-element `Step` array via `std::accumulate` and printing the labeled total. This is the fourth scenario in the prototype pattern example set.

## Unit Under Test
- **File:** `example-4.cpp`
- **Pattern:** Prototype
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Default costs sum to 5
- **Given:** Array `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` with initial `0` runs
- **Then:** `total` equals `5`

### TC-02: Output matches "Scenario 4" label
- **Given:** Unmodified program execution
- **When:** Stdout is read
- **Then:** Output is `Prototype Pattern | Scenario 4 | total=5`

### TC-03: Step with highest cost (index 2) contributes most to total
- **Given:** Array `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** Contribution of `flow[2]` alone is isolated
- **Then:** `flow[2].cost == 2` which is the maximum individual cost

### TC-04: Doubling all costs doubles the total
- **Given:** Array `{Step{2}, Step{2}, Step{4}, Step{2}}`
- **When:** Accumulation runs
- **Then:** Total equals `10` (double of `5`)

### TC-05: `Step` copy is independent — prototype isolation guaranteed
- **Given:** `Step original{3}` and `Step clone = original`
- **When:** `clone.cost` is set to `99`
- **Then:** `original.cost` remains `3`

### TC-06: Process exits with code 0
- **Given:** Normal execution
- **When:** Process terminates
- **Then:** Exit code is `0`

## Edge Cases
- All costs are zero — `total == 0`
- Single element — `std::accumulate` over size-1 range
- One negative cost — signed accumulation is correct
- Integer overflow from large costs — undefined behavior risk
- Long array of many `Step` clones — linear accumulation performance

## Expected Outputs / Assertions
- Program exits with return code `0`
- Stdout contains exactly: `Prototype Pattern | Scenario 4 | total=5`
- `total` equals `5` for the default `{1, 1, 2, 1}` input
