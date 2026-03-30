# Test Plan: example-4.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
Scenario 4 demonstrates the Factory Method pattern through a `constexpr` four-element `Step` array whose aggregate-initialised `cost` fields represent the properties of factory-produced objects. The `std::accumulate` client consumes all four products via a summing lambda, and the "Scenario 4" label in stdout identifies this concrete factory. The determinism of the result — accumulating the same products always yields the same total — is a key correctness property of a well-defined factory method.

### What to Test & How
- Total cost: assert `std::accumulate` over `{1, 1, 2, 1}` from seed `0` returns `5`.
- Aggregate construction: create `Step{3}` and assert `s.cost == 3`, confirming the factory's product type is correctly initialised.
- Uniform-cost scaling: supply four `Step{2}` values and assert total is `8`.
- Non-zero seed accumulation: call `std::accumulate` with seed `5` over `{1, 1, 2, 1}` and assert total is `10`.
- Output label: assert stdout matches exactly `Factory Method Pattern | Scenario 4 | total=5`.
- Single output line: assert exactly one newline-terminated line is written to stdout.

### How the Test Cases Were Developed
TC-01 and TC-02 anchor the test plan to the program's actual `main` behaviour. TC-03 unit-tests `Step` construction because it is the factory's product creation step — if the aggregate initialiser maps arguments to the wrong field, all subsequent tests would produce wrong results. TC-04 uses uniform costs to verify linear scaling, confirming the accumulation iterates exactly four times. TC-05 tests non-zero seed propagation because this is a distinct code path in `std::accumulate` usage and reveals whether the seed is correctly used as the starting accumulator. TC-06 checks output multiplicity to ensure no extra lines are accidentally printed.

## Overview
Demonstrates the Factory Method pattern (Scenario 4) by accumulating the `cost` members of a fixed four-element `Step` array and printing the labeled total. This is the fourth of five factory method scenario examples.

## Unit Under Test
- **File:** `example-4.cpp`
- **Pattern:** Factory Method
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Default input totals to 5
- **Given:** `constexpr` array `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` with initial value `0` completes
- **Then:** `total` equals `5`

### TC-02: Output contains "Scenario 4" label
- **Given:** Unmodified program executed
- **When:** `main` runs
- **Then:** Stdout is `Factory Method Pattern | Scenario 4 | total=5`

### TC-03: Step aggregate initialization sets cost correctly
- **Given:** `Step{3}` created
- **When:** `s.cost` accessed
- **Then:** Value is `3`

### TC-04: Replacing all steps with cost 2 gives total 8
- **Given:** Four `Step{2}` elements
- **When:** Accumulation runs
- **Then:** Total is `8`

### TC-05: Accumulation with non-zero seed adds seed to sum
- **Given:** Initial value `5` and costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` with seed `5` runs
- **Then:** Total is `10`

### TC-06: Program produces exactly one output line
- **Given:** Normal execution
- **When:** All stdout lines are counted
- **Then:** Exactly one newline-terminated line is produced

## Edge Cases
- Zero-cost array — total is `0`
- Single `Step` element — `std::accumulate` range of one
- One negative-cost step — signed sum computed correctly
- Integer overflow from large costs — undefined behavior; note as risk
- Concurrent calls on the same `constexpr` array — no data race (read-only)

## Expected Outputs / Assertions
- Program exits with return code `0`
- Stdout contains exactly: `Factory Method Pattern | Scenario 4 | total=5`
- `total` equals `5` for the `{1, 1, 2, 1}` input
