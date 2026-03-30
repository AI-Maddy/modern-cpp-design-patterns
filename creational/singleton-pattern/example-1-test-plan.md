# Test Plan: example-1.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 1 example illustrates the Singleton pattern by treating the `constexpr` array of four `Step` products and the single `std::accumulate` call as a representation of a shared, unique resource: there is exactly one accumulation pass over the product family, producing one authoritative total. The `cost` field of each `Step` represents a contribution from a pipeline stage to the singleton's aggregate metric, and the "Scenario 1" label identifies which singleton context produced the result.

### What to Test & How
- Accumulation total: assert `std::accumulate` over `{1, 1, 2, 1}` from seed `0` returns `5`.
- Output format: assert stdout matches exactly `Singleton Pattern | Scenario 1 | total=5`.
- Lambda incremental correctness: call the lambda with partial sum `2` and `Step{3}` and assert return value is `5`.
- Uniform-cost scaling: supply four `Step{2}` values and assert total is `8`.
- `constexpr` compile-time integrity: assert `flow[2].cost == 2` via `static_assert`.
- Exit code: assert the process exits with code `0`.

### How the Test Cases Were Developed
TC-01 and TC-02 are derived from the `main` function and form the primary regression assertions. TC-03 unit-tests the lambda in isolation to ensure accumulation logic is correct independently of the array size or contents. TC-04 uses all-equal costs to verify linear scaling — four steps each costing `2` must total `8`, catching any loop count error. TC-05 uses a compile-time `static_assert` on the `constexpr` array to validate data integrity at zero runtime cost. TC-06 checks process exit status as the integration-level completeness indicator.

## Overview
Demonstrates the Singleton pattern (Scenario 1) by accumulating the `cost` fields of a fixed four-element `Step` array with `std::accumulate` and printing the labeled total. The step-cost accumulation models aggregating contributions from a single shared resource across a pipeline.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Singleton
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Default input produces total of 5
- **Given:** `constexpr` array `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` runs with initial `0`
- **Then:** `total` equals `5`

### TC-02: Output matches "Singleton Pattern | Scenario 1 | total=5"
- **Given:** Unmodified program
- **When:** `main` completes
- **Then:** Stdout is `Singleton Pattern | Scenario 1 | total=5`

### TC-03: Lambda correctly sums each cost increment
- **Given:** Partial sum `2` and `Step{cost=3}`
- **When:** Lambda executes
- **Then:** Returns `5`

### TC-04: All-equal costs sum to count times cost value
- **Given:** Four `Step{2}` elements
- **When:** Accumulation runs
- **Then:** Total is `8`

### TC-05: `constexpr` array is compile-time verifiable
- **Given:** Array declared `constexpr`
- **When:** A `static_assert(flow[2].cost == 2)` is added
- **Then:** Compiles without error

### TC-06: Program terminates with exit code 0
- **Given:** Normal execution
- **When:** Process exits
- **Then:** Exit code is `0`

## Edge Cases
- All costs zero — total is `0`
- Single-element array — `std::accumulate` on range of size 1
- Negative cost in one step — algebraic correctness required
- Large cost values — potential `int` overflow (undefined behavior)
- Accumulation with a non-zero initial value — result equals seed plus sum of costs

## Expected Outputs / Assertions
- Program exits with return code `0`
- Stdout contains exactly: `Singleton Pattern | Scenario 1 | total=5`
- `total` equals `5` for the `{1, 1, 2, 1}` input
