# Test Plan: example-4.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the Adapter pattern in the context of cost aggregation: the lambda `[](int sum, const Step& s){ return sum + s.cost; }` adapts the `Step` domain struct into the `int`-fold interface of `std::accumulate`. The `Step{2}` element at index 2 is the single element whose adapted value differs from the baseline, making it the key element for verifying correct adapter behavior when the source value is not uniform.

### What to Test & How
- Verify `total == 5` after `std::accumulate` processes `{Step{1}, Step{1}, Step{2}, Step{1}}` from initial `0`.
- Verify stdout contains exactly `"Adapter Pattern | Scenario 4 | total=5"` (stdout capture).
- Verify `Step{2}`'s contribution of `2` appears exactly once in the total — replacing it with `Step{1}` would reduce `total` to `4`.
- Verify that the summation result is deterministic across multiple executions (no non-deterministic state involved).
- Verify no heap allocation occurs: `flow` is `constexpr std::array` with static storage, and the lambda uses no dynamic memory.
- Testing approach: stdout capture for output verification; reasoning over `constexpr` values to confirm determinism; optional Valgrind/sanitizer run for heap-allocation confirmation.

### How the Test Cases Were Developed
TC-01 pins the ground-truth sum. TC-02 validates the Scenario 4 output label to detect scenario-numbering copy errors. TC-03 focuses on the single non-unit element `Step{2}`, which is the main differentiating input that exercises the adapter's handling of values other than `1`. TC-04 verifies determinism because `std::accumulate` over `constexpr` data must always yield the same result. TC-05 adds the no-heap-allocation property as a testable constraint derived from the `constexpr std::array` declaration. TC-06 closes with the exit-code check.

## Overview
Demonstrates the Adapter Pattern (Scenario 4) by accumulating the `cost` field of a fixed four-element `Step` array using `std::accumulate`, then printing the total to stdout.

## Unit Under Test
- **File:** `example-4.cpp`
- **Pattern:** Adapter
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct summation of four Step costs
- **Given:** A `constexpr` array `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` processes all four elements starting from `0`
- **Then:** `total` equals `5`

### TC-02: Output string matches expected pattern for Scenario 4
- **Given:** Accumulation yields `total=5`
- **When:** `std::cout` formats the output
- **Then:** The exact line `"Adapter Pattern | Scenario 4 | total=5"` is printed

### TC-03: The higher-cost Step{2} is counted once
- **Given:** The array contains exactly one `Step{2}` at index 2
- **When:** The accumulate lambda processes it
- **Then:** The contribution of `2` appears exactly once in the final total

### TC-04: Order of summation is deterministic
- **Given:** `std::accumulate` processes elements in iterator order
- **When:** The four-step array is processed
- **Then:** The result is always `5` regardless of how many times the program is run

### TC-05: No heap allocation occurs
- **Given:** `flow` is a `constexpr std::array` (stack/static storage)
- **When:** `std::accumulate` operates on it
- **Then:** No dynamic memory is allocated or freed

### TC-06: Program exits with code 0
- **Given:** All computations complete successfully
- **When:** `main` returns `0`
- **Then:** The process exit code is `0`

## Edge Cases
- All-zero cost array would yield `total=0`.
- A single-element array `{Step{5}}` would yield `total=5`.
- The `int` accumulator can overflow for very large arrays or very large cost values; the current four-element input is safe.

## Expected Outputs / Assertions
- Stdout line: `"Adapter Pattern | Scenario 4 | total=5"`
- `total == 5`
- Return value of `main` is `0`
