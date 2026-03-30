# Test Plan: example-4.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
Scenario 4 of the Builder series uses a `constexpr std::array<Step, 4>` to represent the four construction stages and applies `std::accumulate` with a lambda to derive the aggregate build cost. The use of `std::array` (rather than a raw C array) makes the element count explicit in the type, which aligns with the Builder pattern's goal of defining products through a precise, typed specification of their parts.

### What to Test & How
- Total cost for default input: assert `std::accumulate` over `{1, 1, 2, 1}` with seed `0` returns `5`.
- Output label: assert stdout is exactly `Builder Pattern | Scenario 4 | total=5`.
- Cost at index 2: read `flow[2].cost` and confirm it is `2` (the highest individual cost).
- Effect of zeroing the peak cost: replace `flow[2].cost` with `0` and assert total drops to `3`.
- Accumulation determinism: run `std::accumulate` twice over the same array and seed and assert both return `5`.
- Scenario label uniqueness: run all five examples and confirm only this one contains `Scenario 4` in its output.

### How the Test Cases Were Developed
TC-01 and TC-02 are derived directly from the `main` function — the numeric assertion and the exact output string. TC-03 inspects the element at index 2 specifically because it is the only step with cost `2`, making it the most distinguishable element and the one most likely to be initialised incorrectly. TC-04 mutates the peak-cost element to `0` and verifies the total drops from `5` to `3`, quantifying that element's contribution precisely. TC-05 runs `std::accumulate` twice to assert determinism — important for a `constexpr` array where the source is immutable and the function should always return the same value. TC-06 checks label uniqueness across all five scenarios to enforce isolation between example outputs.

## Overview
Demonstrates the Builder pattern (Scenario 4) by accumulating the `cost` fields of a four-element `Step` array and printing the labeled total. This is the fourth scenario in the builder pattern example series.

## Unit Under Test
- **File:** `example-4.cpp`
- **Pattern:** Builder
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Correct total for the default flow
- **Given:** `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` runs with initial `0`
- **Then:** `total` is `5`

### TC-02: Output label is "Scenario 4"
- **Given:** Unmodified program
- **When:** `main` runs
- **Then:** Stdout is `Builder Pattern | Scenario 4 | total=5`

### TC-03: Step at index 2 has cost 2 (highest individual cost)
- **Given:** Array `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `flow[2].cost` is read
- **Then:** Value is `2`

### TC-04: Replacing the highest-cost step with cost 0 reduces total
- **Given:** Array modified to `{Step{1}, Step{1}, Step{0}, Step{1}}`
- **When:** Accumulation runs
- **Then:** Total is `3`

### TC-05: Accumulation is deterministic across repeated calls
- **Given:** Same array and initial value passed to `std::accumulate` twice
- **When:** Both calls complete
- **Then:** Both return the same value `5`

### TC-06: Scenario 4 label is unique among the five scenarios
- **Given:** All five example programs are run
- **When:** Their stdout is inspected
- **Then:** Only Scenario 4's output contains the substring `Scenario 4`

## Edge Cases
- All costs are zero — total must be `0`
- Single-element array — minimal range, returns that element's cost
- Array costs summing to negative — signed arithmetic handled correctly
- Initial accumulator value other than `0` — final result is seed + sum of costs
- Overflow: cost sum exceeding `INT_MAX` — undefined behavior; document as known risk

## Expected Outputs / Assertions
- Program exits with return code `0`
- Stdout contains exactly: `Builder Pattern | Scenario 4 | total=5`
- `total` evaluates to `5` for the default input
