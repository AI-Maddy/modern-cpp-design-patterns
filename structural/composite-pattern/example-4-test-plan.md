# Test Plan: example-4.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the Composite pattern by verifying that the lambda is invoked exactly four times — once per leaf node in the composite — and that no leaf is visited more than once or skipped. The fixed-count traversal `std::accumulate` over a four-element array makes the invocation count directly testable, and the correct total `5` depends on all four children being processed uniformly.

### What to Test & How
- Verify `total == 5` for composite leaf nodes `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial `0`.
- Verify stdout emits `"Composite Pattern | Scenario 4 | total=5"` (stdout capture).
- Verify the lambda is invoked exactly 4 times — one invocation per composite child leaf.
- Verify the result `5` matches the manual composite aggregation `1+1+2+1=5`.
- Verify no exceptions are thrown — all composite leaf operations are integer arithmetic on small values.
- Testing approach: stdout capture; invocation-count assertion via a counting wrapper or static reasoning over the four-element array; manual calculation verification.

### How the Test Cases Were Developed
TC-01 pins the composite total. TC-02 validates the Scenario 4 label. TC-03 specifically tests the invocation count — 4 calls for 4 leaves — which is a direct Composite property: every leaf in the structure must be visited exactly once during traversal. TC-04 provides the manual-calculation cross-check, ensuring the programmer's intent and the algorithm's result agree. TC-05 confirms the absence of exceptions, which is relevant since composite traversal should be exception-free for basic integer operations. TC-06 closes with the exit-code assertion.

## Overview
Demonstrates the Composite Pattern (Scenario 4) by aggregating the `cost` field of a four-element `Step` array via `std::accumulate` and printing the total.

## Unit Under Test
- **File:** `example-4.cpp`
- **Pattern:** Composite
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct summation of four Step costs
- **Given:** `constexpr std::array<Step, 4> flow{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` with initial `0` processes all elements
- **Then:** `total` equals `5`

### TC-02: Output line is labeled Scenario 4
- **Given:** `total=5`
- **When:** `std::cout` runs
- **Then:** Stdout contains `"Composite Pattern | Scenario 4 | total=5"`

### TC-03: Lambda processes exactly 4 invocations
- **Given:** The array has 4 elements
- **When:** `std::accumulate` iterates from `begin()` to `end()`
- **Then:** The lambda is called exactly 4 times

### TC-04: Accumulation result matches manual calculation
- **Given:** Costs are `1, 1, 2, 1`
- **When:** Manually summed
- **Then:** `1+1+2+1 = 5`, matching `total`

### TC-05: No exceptions are thrown
- **Given:** All operations are integer arithmetic on small values
- **When:** Program runs
- **Then:** No `std::exception` or other exception propagates

### TC-06: Program exits normally
- **Given:** Normal execution
- **When:** `main` returns
- **Then:** Exit code is `0`

## Edge Cases
- If `flow` contained only `Step{0}` elements, `total` would be `0`.
- An array with mixed positive and negative `cost` values would be handled algebraically.
- The four-element `constexpr` array is never resized.

## Expected Outputs / Assertions
- Stdout line: `"Composite Pattern | Scenario 4 | total=5"`
- `total == 5`
- Return value of `main` is `0`
