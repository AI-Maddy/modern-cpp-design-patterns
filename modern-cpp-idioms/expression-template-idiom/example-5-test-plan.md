# Test Plan: example-5

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 5 of the Expression Template idiom context — the concluding entry in the five-scenario family — by accumulating four `Step::cost` values from a `constexpr` array via `std::accumulate`. The lambda is constructed using aggregate-initialised `Step{N}` values and uses C++11 direct-initialisation; the result is stored in `const int total` and printed with a `"Scenario 5"` label, with stdout flushed on normal program exit (not explicitly via `std::endl`).

### What to Test & How
- Assert `total == 5` for `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial value `0` (in-process value check).
- Capture stdout and assert the exact string `"Expression Template Idiom | Scenario 5 | total=5"` (stdout capture).
- Verify `Step{N}` aggregate initialisation: `Step{2}.cost == 2`, using C++11 direct-initialisation rules (struct member check).
- Confirm `std::accumulate` calls the lambda exactly four times for four elements (iteration count check).
- Verify the output buffer is flushed on normal exit even though `"\n"` rather than `std::endl` is used (normal-exit flushing property).

### How the Test Cases Were Developed
TC-01 is the primary correctness case from fixed data. TC-02 validates the Scenario 5 label. TC-03 confirms `constexpr` compile-time embedding for the array. TC-04 tests the `const Step&` parameter to confirm no unnecessary copies. TC-05 verifies normal-exit flushing as a regression against output loss, and TC-06 confirms cross-scenario consistency by asserting all five scenarios produce `total=5`.

## Overview
Demonstrates Scenario 5 of the Expression Template idiom using the `Step`-cost accumulation pattern, printing a labeled final total.

## Unit Under Test
- **File:** `example-5.cpp`
- **Pattern:** Expression Template Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Default four-step array totals 5
- **Given:** `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` runs with initial value `0`
- **Then:** `total == 5`

### TC-02: Scenario 5 label is in stdout
- **Given:** Normal program completion
- **When:** `std::cout` statement executes
- **Then:** stdout is `"Expression Template Idiom | Scenario 5 | total=5\n"`

### TC-03: `Step` aggregate construction is direct-initialised
- **Given:** `Step{2}` syntax
- **When:** Constructed
- **Then:** `step.cost` equals `2`; aggregate init rules apply (C++11 and later)

### TC-04: `std::accumulate` reduces the four-element range in O(n)
- **Given:** Four elements
- **When:** Accumulated
- **Then:** Lambda is called exactly four times (once per element)

### TC-05: The output stream is not flushed explicitly
- **Given:** `std::cout << "..." << "\n"` (not `std::endl`)
- **When:** Program exits
- **Then:** Buffers flushed on normal exit; output appears in full

### TC-06: Scenarios 1–5 are functionally identical (same costs, same logic)
- **Given:** All five example files use `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** All five programs run
- **Then:** All produce `total=5`; only the scenario number in the label differs

## Edge Cases
- Adding a fifth step `Step{0}`: total stays `5`
- Replacing the only `Step{2}` with `Step{-2}`: total becomes `1`
- Very long input (hypothetical): `std::accumulate` handles any range size
- Non-integer `cost` type (hypothetical float): precision must be considered

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Expression Template Idiom | Scenario 5 | total=5\n"`
- `main` returns `0`
