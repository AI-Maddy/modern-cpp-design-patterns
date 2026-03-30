# Test Plan: example-5.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
Scenario 5, the final Factory Method example, folds a four-element `Step` product array with `std::accumulate` and a stateless lambda to produce the aggregate cost, labelling the output "Scenario 5". As the closing scenario, this file validates that the factory method's product-accumulation contract is invariant across all five concrete factory variants: the same lambda, same product type, and same cost structure produce the same total, with only the scenario identifier varying.

### What to Test & How
- Accumulation total: assert `std::accumulate` over `{1, 1, 2, 1}` from seed `0` returns `5`.
- Output format: assert stdout matches exactly `Factory Method Pattern | Scenario 5 | total=5`.
- Lambda statelessness: call the lambda with the same `sum` and `Step` inputs twice and assert both return the same value with no side effects.
- Commutativity: accumulate `{2, 1, 1, 1}` (reversed first cost) and assert total is still `5`.
- Scenario 5 as highest number: enumerate all `example-*.cpp` files in the `factory-method-pattern` directory and confirm `example-5.cpp` is the highest-numbered.
- Cost field exclusivity: accumulate `{Step{3}, Step{4}}` and assert total is `7`, confirming only the `cost` field contributes.

### How the Test Cases Were Developed
TC-01 and TC-02 are taken from the `main` function and represent the primary correctness criteria. TC-03 verifies lambda statelessness, which is the property that makes the Factory Method's product creation repeatable — a stateful lambda would produce different totals across multiple assemblies of the same factory. TC-04 tests commutativity to confirm that product ordering does not affect the aggregate, which is a characteristic of summation-based clients. TC-05 ensures no higher-numbered scenario file exists, enforcing the structural completeness of the five-scenario series. TC-06 provides a minimal two-product test that isolates the lambda's sole data path (`cost` field only).

## Overview
Demonstrates the Factory Method pattern (Scenario 5) — the final scenario in the factory method series — by accumulating `Step` costs via `std::accumulate` and printing the labeled total. The "Scenario 5" label marks completion of the five-scenario Factory Method example set.

## Unit Under Test
- **File:** `example-5.cpp`
- **Pattern:** Factory Method
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Default input produces total of 5
- **Given:** Array `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` runs with initial `0`
- **Then:** `total` equals `5`

### TC-02: Output label is "Scenario 5"
- **Given:** Unmodified program
- **When:** `main` completes
- **Then:** Stdout is `Factory Method Pattern | Scenario 5 | total=5`

### TC-03: Lambda does not capture or mutate external state
- **Given:** Lambda `[](int sum, const Step& s){ return sum + s.cost; }`
- **When:** Invoked independently on the same arguments
- **Then:** Always returns the same value; no captured mutable state

### TC-04: Sum is commutative — reordering steps yields same total
- **Given:** Costs in order `{2, 1, 1, 1}` vs `{1, 1, 2, 1}`
- **When:** Both are accumulated from `0`
- **Then:** Both produce `5`

### TC-05: "Scenario 5" is the highest-numbered Factory Method example
- **Given:** The `factory-method-pattern` directory
- **When:** All `example-*.cpp` files are enumerated
- **Then:** The highest scenario number is `5`

### TC-06: Cost field is the only contributor to the aggregate total
- **Given:** Two `Step` objects with different `cost` values
- **When:** Both are accumulated
- **Then:** Total equals the arithmetic sum of their `cost` fields alone

## Edge Cases
- All costs zero — total is `0`; label still printed
- Single element in array — minimal non-empty accumulation range
- Negative cost in one step — signed arithmetic must produce correct sum
- Very large positive costs — risk of `int` overflow (undefined behavior)
- `constexpr` array — verifiable at compile time via `static_assert`

## Expected Outputs / Assertions
- Program exits with return code `0`
- Stdout contains exactly: `Factory Method Pattern | Scenario 5 | total=5`
- `total` equals `5` for the `{1, 1, 2, 1}` input
