# Test Plan: example-1

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 1 of the Type Erasure idiom context by accumulating `Step::cost` values from a `constexpr std::array<Step, 4>` using `std::accumulate`. The lambda is stateless and reentrant — it erases any notion of per-call state — and `const int total` is printed with a `"Scenario 1"` label. The pattern illustrates type-erased, stateless computation over a uniform `Step` element type.

### What to Test & How
- Assert `total == 5` for `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial value `0` (in-process value check).
- Capture stdout and assert the exact string `"Type Erasure Idiom | Scenario 1 | total=5"` (stdout capture).
- Verify the lambda is stateless and reentrant: calling it from multiple sites with the same arguments always returns the same result.
- Confirm all four array elements are consumed by `std::accumulate` (range coverage check).
- Verify `const int total` is read-only after initialisation: no post-computation mutation possible.

### How the Test Cases Were Developed
TC-01 is the canonical correctness case from the fixed data. TC-02 validates the Scenario 1 label. TC-03 tests lambda reentrance and statelessness — a type-erasure-aligned property. TC-04 confirms full element coverage. TC-05 and TC-06 probe `const int total` immutability and exit-code correctness.

## Overview
Demonstrates Scenario 1 of the Type Erasure idiom by accumulating `Step::cost` values from a fixed constexpr array and printing the labeled result.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Type Erasure Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Total for {1,1,2,1} is 5
- **Given:** `constexpr std::array<Step,4>`
- **When:** `std::accumulate` with initial `0`
- **Then:** `total == 5`

### TC-02: Scenario 1 label printed
- **Given:** Normal execution
- **When:** cout runs
- **Then:** stdout is `"Type Erasure Idiom | Scenario 1 | total=5\n"`

### TC-03: Lambda is stateless and reentrant
- **Given:** Empty capture list
- **When:** Lambda called from multiple call sites (hypothetical)
- **Then:** No shared state; same result for same input

### TC-04: All four steps are consumed
- **Given:** Four-element range
- **When:** Iterated by `std::accumulate`
- **Then:** Lambda invoked four times; no element skipped

### TC-05: `const int total` documents immutability of result
- **Given:** `const int total`
- **When:** Code reviewed
- **Then:** No accidental mutation after initial assignment

### TC-06: Program terminates with exit code 0
- **Given:** No exception paths
- **When:** `return 0` reached
- **Then:** OS exit code `0`; test harness sees PASS

## Edge Cases
- Zero cost: neutral
- Negative cost: total decremented
- Single element: total equals that element's cost
- Large values: overflow possible for sums beyond `INT_MAX`

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Type Erasure Idiom | Scenario 1 | total=5\n"`
- `main` returns `0`
