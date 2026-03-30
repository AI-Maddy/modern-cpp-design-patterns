# Test Plan: example-3.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
Scenario 3 of the Builder series applies the same step-accumulation assembly model — four `Step` structs with individual `cost` values folded left-to-right by `std::accumulate` — and produces the total build cost labelled "Scenario 3". This example sits at the midpoint of the five-scenario set and validates that the builder's cost-accumulation director works consistently regardless of which scenario variant is being assembled.

### What to Test & How
- Total cost: accumulate `{1, 1, 2, 1}` from `0` and assert total is `5`.
- `Step` data member: construct `Step{5}` and assert `s.cost == 5`, confirming the aggregate has only the `cost` field.
- Identity seed: accumulate any array with initial value `0` and confirm the result equals the arithmetic sum of costs.
- Uniform costs: supply four `Step{3}` values and assert the total is `12` (linear scaling check).
- Output label: assert stdout matches exactly `Builder Pattern | Scenario 3 | total=5`.
- Clean exit: assert exit code is `0`.

### How the Test Cases Were Developed
TC-01 and TC-02 are derived from the `main` sequence and the output format string, covering the two primary observable results of running the program. TC-03 unit-tests the `Step` struct's single-member layout to establish that `cost` is the only contribution path, preventing a false assumption that additional hidden fields might exist. TC-04 uses initial value `0` as an explicit identity-element test to confirm the seed does not artificially inflate results. TC-05 uses uniform costs to verify linear accumulation scaling — four steps each costing `3` must yield `12`, catching any loop count error. TC-06 verifies clean process termination as the integration-level health check.

## Overview
Demonstrates the Builder pattern (Scenario 3) by summing the `cost` fields of a four-element `Step` array with `std::accumulate` and printing the labeled result. The "Scenario 3" label distinguishes this example within the builder pattern series.

## Unit Under Test
- **File:** `example-3.cpp`
- **Pattern:** Builder
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Default input produces total of 5
- **Given:** `constexpr` array `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` is applied with initial value `0`
- **Then:** `total` equals `5`

### TC-02: Output is labelled Scenario 3 with correct total
- **Given:** Unmodified program executed
- **When:** stdout is captured
- **Then:** Output is `Builder Pattern | Scenario 3 | total=5`

### TC-03: Cost field is the sole data member of Step
- **Given:** `Step{5}` constructed via aggregate initialization
- **When:** `s.cost` is accessed
- **Then:** Value is `5`; no other members exist

### TC-04: Accumulator initial value of 0 acts as identity for addition
- **Given:** Any array of `Step` values and initial sum `0`
- **When:** Accumulation runs
- **Then:** Result equals the arithmetic sum of all `cost` values

### TC-05: Consecutive equal costs sum linearly
- **Given:** Four `Step` values each with `cost=3`
- **When:** `std::accumulate` runs
- **Then:** Total equals `12`

### TC-06: Process exits cleanly
- **Given:** Normal program execution
- **When:** `main` returns `0`
- **Then:** Exit code observed is `0`

## Edge Cases
- All-zero costs — total is `0`; output must still appear
- Array with one element of large cost — verifies single-pass accumulation
- Mixed sign costs that cancel to `0` — total must be `0`
- `constexpr` array cannot be modified at runtime — mutation attempts should not compile
- Non-trivial cost structure (e.g., all costs prime numbers) — accumulation is still correct

## Expected Outputs / Assertions
- Program exits with return code `0`
- Stdout contains exactly: `Builder Pattern | Scenario 3 | total=5`
- `total` equals `5` for `{1, 1, 2, 1}` input
