# Test Plan: example-2.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
Scenario 2 reinforces the Builder pattern by iterating over the same four-stage `Step` array as Scenario 1 and applying an inline summing lambda via `std::accumulate` to compute the total build cost. The structural identity between scenarios highlights that the builder's assembly logic (the lambda) is separable from the product label (the "Scenario 2" string), demonstrating how the same director–builder contract can produce differently-named results by swapping only the output identifier.

### What to Test & How
- Accumulation correctness: assert `std::accumulate` over `{1, 1, 2, 1}` with seed `0` returns `5`.
- Label distinctness: capture stdout and confirm the string contains `Scenario 2` and the total is `5`.
- Lambda const-correctness: confirm the `const Step&` parameter is not mutated — the lambda reads `s.cost` and returns `sum + s.cost` with no write to `s`.
- Two-element accumulation: supply `{Step{3}, Step{4}}` and assert the total is `7`, verifying the lambda chains two steps correctly.
- Cross-scenario label difference: run Scenario 1 and Scenario 2 back-to-back and assert their outputs differ only in the digit after "Scenario ".
- Compile-time array integrity: assert `flow[2].cost == 2` via `static_assert` to validate the `constexpr` array without executing the program.

### How the Test Cases Were Developed
TC-01 and TC-02 are taken from the `main` body and anchor the test plan to the program's actual behaviour. TC-03 was added to verify that the lambda does not accidentally modify the `Step` objects it reads — a silent mutation would be invisible in the output but would corrupt the source array. TC-04 uses a two-element array as a minimal multi-step case that still exercises the lambda's chaining behaviour without depending on a full four-element array. TC-05 compares output strings across Scenario 1 and 2 to confirm the only difference is the scenario digit, enforcing the structural consistency of the example series. TC-06 uses a `static_assert` to check `constexpr` array content at compile time, making it a zero-runtime-cost guard.

## Overview
Demonstrates the Builder pattern (Scenario 2) by accumulating the `cost` fields of a four-element `Step` array using `std::accumulate` and printing the labeled total. The program is structurally identical to Scenario 1, differentiated by its "Scenario 2" output label.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** Builder
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Correct total for default input
- **Given:** Array `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` runs with initial sum `0`
- **Then:** Total equals `5`

### TC-02: Output label identifies Scenario 2
- **Given:** Unmodified program
- **When:** `main` completes
- **Then:** Stdout is `Builder Pattern | Scenario 2 | total=5`

### TC-03: Lambda is a pure summation — no mutation of `Step`
- **Given:** A `const Step&` passed to the lambda
- **When:** The lambda executes
- **Then:** Only `sum + s.cost` is returned; `s` is not modified

### TC-04: Two-element sub-array sums correctly
- **Given:** `{Step{3}, Step{4}}` with initial sum `0`
- **When:** Accumulation runs
- **Then:** Total is `7`

### TC-05: Scenario 2 output differs from Scenario 1 only in label
- **Given:** Both Scenario 1 and Scenario 2 programs run
- **When:** Outputs are compared character-by-character
- **Then:** Only the digit after "Scenario " differs (`1` vs `2`); `total=5` is the same

### TC-06: `constexpr` array — verifiable at compile time
- **Given:** The `flow` array declared `constexpr`
- **When:** A `static_assert` checks `flow[2].cost == 2`
- **Then:** Assertion passes at compile time

## Edge Cases
- All costs zero — total is `0`, output still printed
- Negative costs — algebraic summation must be correct
- Single `Step` element — boundary case for accumulation range
- Costs producing total of `0` from mixed positive/negative values
- Array size of zero — accumulate returns initial value `0`

## Expected Outputs / Assertions
- Program exits with return code `0`
- Stdout contains exactly: `Builder Pattern | Scenario 2 | total=5`
- `total` equals `5` for the `{1, 1, 2, 1}` input
