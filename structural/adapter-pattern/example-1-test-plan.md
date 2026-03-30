# Test Plan: example-1.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example illustrates the Adapter concept by using `std::accumulate` with a custom lambda as an adapter between the `Step` struct's internal `cost` field and the standard integer-summation interface. The lambda `[](int sum, const Step& s){ return sum + s.cost; }` adapts a sequence of heterogeneous `Step` objects into the homogeneous `int`-reduction interface expected by `std::accumulate`, letting `main` consume the total without knowing the `Step` struct's field layout.

### What to Test & How
- Verify that `std::accumulate` over `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial value `0` yields `total == 5`.
- Verify that the printed line matches exactly `"Adapter Pattern | Scenario 1 | total=5"` (stdout capture).
- Verify that the lambda's initial accumulator value of `0` is respected by tracing intermediate sums `0 → 1 → 2 → 4 → 5`.
- Verify that all four elements are visited: omitting any element would produce a total different from `5`.
- Verify that the lambda is side-effect-free: `flow` remains `{1,1,2,1}` after accumulation (enforced by `constexpr` and `const Step&`).
- Testing approach: process-level stdout capture to assert the output line; optionally unit-test the lambda directly with known `(sum, Step)` argument pairs.

### How the Test Cases Were Developed
TC-01 derives directly from the single computation in `main` — the four-element `constexpr` array with costs `{1,1,2,1}` summing to `5`. TC-02 maps the one observable output of the program to a string-match assertion. TC-03 and TC-04 were added to cover the two internal boundaries of `std::accumulate`: the initial-value contract and the full-range-coverage contract, ensuring no off-by-one or initialization bug is hidden. TC-05 verifies the immutability invariant mandated by the `const Step&` parameter. TC-06 confirms the process terminates cleanly, closing the observable behavior surface.

## Overview
Demonstrates the Adapter Pattern (Scenario 1) by accumulating the `cost` field of a fixed four-element `Step` array using `std::accumulate`, then printing the total to stdout.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Adapter
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct summation of four Step costs
- **Given:** A `constexpr` array of `Step` values with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with an initial value of `0` and the lambda `sum + s.cost`
- **Then:** `total` equals `5`

### TC-02: Output string matches expected pattern
- **Given:** The accumulation completes with `total=5`
- **When:** `std::cout` prints the result
- **Then:** The line `"Adapter Pattern | Scenario 1 | total=5"` appears on stdout

### TC-03: Initial accumulator value of zero is respected
- **Given:** The lambda starts with `sum=0`
- **When:** Each `Step::cost` is added sequentially
- **Then:** The intermediate values are `0→1→2→4→5`; the final result is `5`

### TC-04: Array is fully iterated (no element skipped)
- **Given:** `flow.begin()` and `flow.end()` define a range of exactly 4 elements
- **When:** `std::accumulate` traverses the range
- **Then:** All four cost values `{1,1,2,1}` contribute to the total; no element is missed

### TC-05: Lambda captures no external state and is side-effect-free
- **Given:** The accumulation lambda `[](int sum, const Step& s){ return sum + s.cost; }`
- **When:** Called repeatedly with different `(sum, step)` pairs
- **Then:** The lambda returns the correct partial sum each time without mutating any external variable

### TC-06: Program exits with code 0
- **Given:** The accumulate and print operations succeed
- **When:** `main` returns
- **Then:** The exit code is `0`

## Edge Cases
- The array size is compile-time fixed at 4; there is no dynamic allocation, so no empty-array or size-mismatch edge case applies at runtime.
- All `Step::cost` values are positive integers; the sum cannot underflow for these inputs.
- If a `Step::cost` were `0`, the total would be reduced accordingly; the lambda handles this correctly.
- If all costs were `0`, `total` would equal `0` and the output would read `total=0`.

## Expected Outputs / Assertions
- Stdout line: `"Adapter Pattern | Scenario 1 | total=5"`
- `total == 5`
- Return value of `main` is `0`
