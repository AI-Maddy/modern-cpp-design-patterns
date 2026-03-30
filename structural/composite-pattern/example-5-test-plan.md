# Test Plan: example-5.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This final Composite scenario emphasizes that the composite total is a compile-time-predictable value: because all leaf inputs are `constexpr`, the composite aggregate `5` can in principle be verified at compile time. The Composite pattern's key contribution here is the invariant that the parent total exactly equals the sum of all leaf costs — and because no runtime variability exists, this invariant holds unconditionally.

### What to Test & How
- Verify `total == 5` for `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial `0`.
- Verify stdout contains `"Composite Pattern | Scenario 5 | total=5"` and no other scenario number (stdout capture).
- Verify `const Step&` in the lambda enforces read-only leaf access across all four composite children.
- Verify `total` is a compile-time-predictable value: since inputs are `constexpr`, a `static_assert` or constexpr-evaluation could confirm `5` before runtime.
- Verify the `"Scenario 5"` label is the last in the composite scenario series.
- Testing approach: stdout capture; `const`-correctness inspection; optional `constexpr` compile-time assertion on the total.

### How the Test Cases Were Developed
TC-01 establishes the series-final correctness anchor. TC-02 validates the output label. TC-03 and TC-04 together address the two immutability angles: TC-03 checks `const Step&` at the access level, and TC-04 asserts `constexpr`-derived compile-time predictability of the composite total — the highest-confidence form of correctness for this file. TC-05 confirms the scenario is numbered correctly as the last in the series, guarding against off-by-one labeling. TC-06 closes with exit-code verification.

## Overview
Demonstrates the Composite Pattern (Scenario 5) by aggregating the `cost` field of a four-element `Step` array via `std::accumulate` and printing the total.

## Unit Under Test
- **File:** `example-5.cpp`
- **Pattern:** Composite
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct summation of four Step costs
- **Given:** `constexpr std::array<Step, 4> flow{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` runs with initial `0`
- **Then:** `total` equals `5`

### TC-02: Output line is labeled Scenario 5
- **Given:** `total=5`
- **When:** `std::cout` runs
- **Then:** Stdout contains `"Composite Pattern | Scenario 5 | total=5"`

### TC-03: Scenario 5 is the final scenario in the series
- **Given:** Scenarios 1–5 are otherwise identical
- **When:** This executable runs
- **Then:** Its output contains `"Scenario 5"` and no other scenario number

### TC-04: `const Step&` in lambda prevents write-back to array
- **Given:** `flow` is `constexpr`; lambda parameter is `const Step& s`
- **When:** Lambda runs
- **Then:** Compiler enforces read-only access to `s.cost`

### TC-05: Total is a compile-time-predictable value
- **Given:** All inputs are compile-time constants
- **When:** Program runs
- **Then:** `total` is always exactly `5`

### TC-06: Program exits with code 0
- **Given:** All operations succeed
- **When:** `main` returns
- **Then:** Exit code is `0`

## Edge Cases
- Replacing `Step{2}` with `Step{3}` would produce `total=6`.
- Replacing `Step{2}` with `Step{0}` would produce `total=3`.
- Integer overflow is not possible with inputs of this magnitude.

## Expected Outputs / Assertions
- Stdout line: `"Composite Pattern | Scenario 5 | total=5"`
- `total == 5`
- Return value of `main` is `0`
