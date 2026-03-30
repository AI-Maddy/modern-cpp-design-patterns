# Test Plan: example-2.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
Scenario 2 demonstrates the Singleton pattern through a single shared accumulation pass over four `Step` products, producing one authoritative total labelled "Scenario 2". The lambda operates on the `Step` objects via a `const Step&` parameter, guaranteeing that the singleton's product catalogue (the `constexpr` array) is never mutated during consumption — mirroring the singleton's principle that the shared instance's state is controlled and not inadvertently altered by clients.

### What to Test & How
- Accumulation result: assert `std::accumulate` over `{1, 1, 2, 1}` from `0` returns `5`.
- Scenario 2 label: capture stdout and assert output is exactly `Singleton Pattern | Scenario 2 | total=5`.
- Lambda const-correctness: confirm the `const Step&` parameter is not mutated — lambda reads `s.cost` and returns `sum + s.cost` only.
- Effect of zeroing the peak-cost step: replace `Step{2}` at index 2 with `Step{0}` and assert total is `3`.
- Scenario label uniqueness across all five: run all five examples and confirm only this one outputs `Scenario 2`.
- Exit code: assert process exits with code `0`.

### How the Test Cases Were Developed
TC-01 and TC-02 are the primary assertions from `main`. TC-03 tests `const`-correctness of the lambda's step parameter — a mutation here would corrupt the shared `constexpr` array and violate the singleton's immutable-catalogue guarantee. TC-04 zeroes the peak-cost element and verifies the total drops from `5` to `3`, confirming that element's contribution is exactly `2` and that the accumulation does not have hidden offsets. TC-05 runs all five singleton examples to enforce unique label output per scenario, catching copy-paste scenario-number errors. TC-06 checks process termination.

## Overview
Demonstrates the Singleton pattern (Scenario 2) by summing the `cost` fields of a four-element `Step` array and printing the labeled total. The "Scenario 2" label distinguishes this example within the singleton pattern series.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** Singleton
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Default input totals to 5
- **Given:** Array `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` with initial `0` runs
- **Then:** `total` equals `5`

### TC-02: Output is labelled "Scenario 2"
- **Given:** Unmodified program
- **When:** `main` runs
- **Then:** Stdout is `Singleton Pattern | Scenario 2 | total=5`

### TC-03: Lambda does not mutate the Step reference
- **Given:** A `const Step& s` passed to the lambda
- **When:** Lambda executes
- **Then:** `s.cost` is read-only; the lambda returns `sum + s.cost` without modifying `s`

### TC-04: Replacing the Step with cost 2 with cost 0 reduces total to 3
- **Given:** Array `{Step{1}, Step{1}, Step{0}, Step{1}}`
- **When:** Accumulation runs
- **Then:** Total equals `3`

### TC-05: Scenario 2 output is unique among the five singleton examples
- **Given:** All five singleton example programs run
- **When:** Their stdout labels are compared
- **Then:** Only Scenario 2's output contains `Scenario 2`

### TC-06: Exit code is 0
- **Given:** Normal execution
- **When:** `main` returns
- **Then:** Process exit code is `0`

## Edge Cases
- All zero costs — total is `0`; output still produced
- Single element — minimum range for `std::accumulate`
- Negative cost — correct algebraic sum
- Large costs — `int` overflow is undefined behavior
- Empty array — `std::accumulate` returns initial value `0`

## Expected Outputs / Assertions
- Program exits with return code `0`
- Stdout contains exactly: `Singleton Pattern | Scenario 2 | total=5`
- `total` equals `5` for the `{1, 1, 2, 1}` input
