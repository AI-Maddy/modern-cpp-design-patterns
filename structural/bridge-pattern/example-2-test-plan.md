# Test Plan: example-2.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example reinforces the Bridge pattern by keeping the traversal abstraction (`std::accumulate` over `flow`) independent of the cost-extraction implementation (the lambda). The `Step{2}` element at index 2 is the critical bridge test case: it is the one element whose implemented cost differs from the unit cost of the others, and the bridge must correctly relay that larger value into the accumulated total.

### What to Test & How
- Verify `total == 5` for `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial accumulator `0`.
- Verify stdout emits `"Bridge Pattern | Scenario 2 | total=5"` (stdout capture to separate from Scenario 1).
- Verify `Step{2}`'s contribution of `2` is correctly bridged: the total `5` equals `1+1+2+1`, not `4` (which would indicate `Step{2}` was misread as `Step{1}`).
- Verify the iterator range is non-empty (`begin() != end()`), confirming at least one lambda invocation occurs.
- Verify the `"Scenario 2"` label uniquely distinguishes this file's output.
- Testing approach: stdout capture; manual hand-check of `1+1+2+1=5`; iterator-range non-empty assertion.

### How the Test Cases Were Developed
TC-01 pins the correct sum. TC-02 validates the scenario label with an explicit stdout assertion. TC-03 singles out the `Step{2}` contribution because it is the only element that exercises the bridge with a non-unit cost, making it the most discriminating test data point. TC-04 checks that the iterator range is non-trivially occupied, preventing a false-positive from an empty-range early return. TC-05 validates the Scenario 2 label. TC-06 closes with exit-code verification.

## Overview
Demonstrates the Bridge Pattern (Scenario 2) by summing the `cost` field of a fixed four-element `Step` array via `std::accumulate` and printing the result to stdout.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** Bridge
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct summation of four Step costs
- **Given:** `constexpr std::array<Step, 4> flow{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` is called
- **Then:** `total` equals `5`

### TC-02: Output line is labeled Scenario 2
- **Given:** `total=5`
- **When:** `std::cout` prints
- **Then:** Stdout contains `"Bridge Pattern | Scenario 2 | total=5"`

### TC-03: Step{2} contributes correctly
- **Given:** The third element has `cost=2`
- **When:** Accumulated
- **Then:** Its contribution is distinct from the three `Step{1}` elements and the total is `1+1+2+1=5`

### TC-04: Iterator range is not empty
- **Given:** Array has 4 elements
- **When:** `begin() != end()`
- **Then:** Accumulation performs at least one lambda invocation

### TC-05: Scenario 2 output is distinct from Scenario 1
- **Given:** Both scenarios use identical arrays and algorithms
- **When:** Scenario 2 executable runs
- **Then:** The label `"Scenario 2"` differentiates the output

### TC-06: Program exits normally
- **Given:** No exceptions are thrown
- **When:** `main` returns
- **Then:** Exit code is `0`

## Edge Cases
- Replacing all `Step` costs with `0` would print `total=0`.
- A single-element array would give `total` equal to that element's `cost`.
- Integer overflow is not a concern with these small constant values.

## Expected Outputs / Assertions
- Stdout line: `"Bridge Pattern | Scenario 2 | total=5"`
- `total == 5`
- Return value of `main` is `0`
