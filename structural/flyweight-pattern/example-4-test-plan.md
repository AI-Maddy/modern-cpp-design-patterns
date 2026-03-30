# Test Plan: example-4.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example reinforces the Flyweight pattern by highlighting the extrinsic cost hierarchy: `Step{2}` carries a heavier extrinsic cost than the three `Step{1}` instances, yet all four share the same intrinsic `Step` struct definition. The lambda extracts and aggregates extrinsic costs correctly, producing a total that reflects the full diversity of extrinsic values. The aggregate `5` represents all flyweight instances' combined extrinsic contributions.

### What to Test & How
- Verify `total == 5` for extrinsic costs `{1, 1, 2, 1}` accumulated from initial `0`.
- Verify stdout emits `"Flyweight Pattern | Scenario 4 | total=5"` (stdout capture).
- Verify `Step{2}` contributes an extrinsic cost of `2` — twice that of each `Step{1}` — correctly handled by the same lambda.
- Verify the full aggregate `total=5` equals the sum of all four extrinsic costs, confirming no flyweight instance is missed.
- Verify the `"Scenario 4"` label uniquely identifies this output within the five-scenario flyweight set.
- Testing approach: stdout capture; value-level check on the `Step{2}` contribution; aggregate verification.

### How the Test Cases Were Developed
TC-01 pins the aggregate extrinsic total. TC-02 validates the Scenario 4 label. TC-03 targets `Step{2}` as the element with the highest extrinsic cost in the set — the boundary case where the extrinsic value is `2` rather than `1`, making it the most discriminating element for a field-access correctness test. TC-04 frames the aggregate in Flyweight terms: `total=5` is the correct sum of all four flyweight extrinsic costs, providing a holistic assertion. TC-05 validates label uniqueness. TC-06 closes with the exit-code check.

## Overview
Demonstrates the Flyweight Pattern (Scenario 4) by reusing the `Step` type definition across multiple instances and accumulating their `cost` via `std::accumulate`.

## Unit Under Test
- **File:** `example-4.cpp`
- **Pattern:** Flyweight
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct summation of four Step costs
- **Given:** `constexpr std::array<Step, 4> flow{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` runs with initial `0`
- **Then:** `total` equals `5`

### TC-02: Output line is labeled Scenario 4
- **Given:** `total=5`
- **When:** `std::cout` runs
- **Then:** Stdout contains `"Flyweight Pattern | Scenario 4 | total=5"`

### TC-03: Step{2} represents a heavier extrinsic cost
- **Given:** `Step{2}` at index 2 has a cost twice that of `Step{1}`
- **When:** Accumulated
- **Then:** Its contribution of `2` is larger than each of the three unit-cost steps

### TC-04: Aggregate correctly represents the sum of all flyweight instances
- **Given:** All four `Step` objects are processed
- **When:** Summation completes
- **Then:** `total=5` is the correct aggregate of all extrinsic costs

### TC-05: Scenario 4 output is unique in the flyweight series
- **Given:** Scenarios 1–5 use the same computation
- **When:** Scenario 4 runs
- **Then:** The label `"Scenario 4"` uniquely identifies the output

### TC-06: Program exits with code 0
- **Given:** Clean execution
- **When:** `main` returns
- **Then:** Exit code is `0`

## Edge Cases
- `Step{-1}` would produce a `total` below `5`.
- Changing initial accumulator from `0` to `5` would yield `total=10`.
- Array bounds are fixed at compile time; no runtime out-of-bounds is possible.

## Expected Outputs / Assertions
- Stdout line: `"Flyweight Pattern | Scenario 4 | total=5"`
- `total == 5`
- Return value of `main` is `0`
