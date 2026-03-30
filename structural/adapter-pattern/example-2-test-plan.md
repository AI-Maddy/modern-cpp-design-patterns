# Test Plan: example-2.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the Adapter concept by translating the `Step` struct's `cost` field into the `int` summation interface of `std::accumulate` via a stateless lambda. The lambda acts as an adapter, converting each `Step` object — which has a member that `std::accumulate` cannot access natively — into a plain integer contribution, allowing the standard algorithm to aggregate a collection of domain objects it was not designed to understand directly.

### What to Test & How
- Verify `total == 5` after `std::accumulate` processes `{Step{1}, Step{1}, Step{2}, Step{1}}` starting from `0`.
- Verify stdout emits exactly `"Adapter Pattern | Scenario 2 | total=5"` (stdout capture to distinguish from Scenario 1).
- Verify partial sums follow the sequence `0 → 1 → 2 → 4 → 5`, confirming left-to-right processing.
- Verify the full iterator range `[begin, end)` is traversed with no element skipped.
- Verify `flow` is unmodified after accumulation, enforced by `constexpr` and the `const Step&` lambda parameter.
- Testing approach: process-level stdout capture for output assertions; direct lambda invocation with known pairs `(sum, Step{N})` to unit-test the adapter function in isolation.

### How the Test Cases Were Developed
TC-01 pins the computed result against the ground-truth hand-calculation `1+1+2+1=5`. TC-02 validates the Scenario 2 label in the output, catching copy-paste errors between scenario files. TC-03 and TC-04 cover the adapter's traversal contract: TC-03 verifies the step-by-step accumulation path, and TC-04 confirms the range boundary covers all four elements. TC-05 confirms the `constexpr` immutability guarantee of the adapted source data. TC-06 ensures clean program termination as the final observable behavior.

## Overview
Demonstrates the Adapter Pattern (Scenario 2) by accumulating the `cost` field of a fixed four-element `Step` array using `std::accumulate`, then printing the total to stdout.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** Adapter
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct summation of four Step costs
- **Given:** A `constexpr` array of `Step` values with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with an initial value of `0` and the lambda `sum + s.cost`
- **Then:** `total` equals `5`

### TC-02: Output string matches expected pattern for Scenario 2
- **Given:** The accumulation completes with `total=5`
- **When:** `std::cout` prints the result
- **Then:** The line `"Adapter Pattern | Scenario 2 | total=5"` appears on stdout

### TC-03: Lambda correctly adds each step cost to running sum
- **Given:** Starting accumulator `sum=0`
- **When:** Steps `{1,1,2,1}` are processed in order
- **Then:** Partial sums are `0→1→2→4→5`

### TC-04: The array iterator range covers all 4 elements
- **Given:** `flow.begin()` points to `Step{1}` and `flow.end()` is one-past the last `Step{1}`
- **When:** `std::accumulate` iterates the full range
- **Then:** All four elements are visited exactly once

### TC-05: `cost` field access is read-only and does not mutate the array
- **Given:** `flow` is declared `constexpr`
- **When:** The lambda accesses `s.cost` via a `const Step&` reference
- **Then:** No element of `flow` is modified

### TC-06: Program exits with code 0
- **Given:** The accumulate and print operations succeed
- **When:** `main` returns
- **Then:** The exit code is `0`

## Edge Cases
- The `Step` struct has a single field `int cost`; negative cost values would reduce the sum but the logic handles them correctly.
- An array of all-zero costs would produce `total=0`.
- Because the array is `constexpr` and its size is fixed, no runtime bounds issues are possible.

## Expected Outputs / Assertions
- Stdout line: `"Adapter Pattern | Scenario 2 | total=5"`
- `total == 5`
- Return value of `main` is `0`
