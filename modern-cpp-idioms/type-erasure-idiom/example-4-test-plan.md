# Test Plan: example-4

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 4 of the Type Erasure idiom context with the standard `Step`-accumulation pipeline, labelled `"Scenario 4"`. The lambda is compatible with `std::function<int(int, const Step&)>` — a classic type-erasure wrapper — though it is used directly here without wrapping to avoid overhead. The `std::accumulate` call is a non-modifying sequence operation that leaves the `constexpr` array unchanged.

### What to Test & How
- Assert `total == 5` for costs `{1, 1, 2, 1}` with initial value `0` (in-process value check).
- Capture stdout and assert the exact string `"Type Erasure Idiom | Scenario 4 | total=5"` (stdout capture).
- Verify the lambda is compatible with `std::function<int(int, const Step&)>` wrapping (hypothetical wrapping compatibility check).
- Confirm `std::accumulate` is a non-modifying operation: the `constexpr` array is unchanged after the call.
- Verify the initial value type `int` prevents any narrowing conversion from `Step::cost`.

### How the Test Cases Were Developed
TC-01 is the canonical correctness case. TC-02 validates the Scenario 4 label. TC-03 tests the lambda's compatibility with `std::function` wrapping, which is the standard type-erasure mechanism for callables. TC-04 confirms non-modifying behaviour. TC-05 checks that the initial value type prevents narrowing. TC-06 establishes Scenarios 4–5 cross-consistency.

## Overview
Demonstrates Scenario 4 of the Type Erasure idiom with the Step-cost accumulation pipeline and a Scenario-4-labeled output.

## Unit Under Test
- **File:** `example-4.cpp`
- **Pattern:** Type Erasure Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Sum of {1,1,2,1} is 5
- **Given:** Standard constexpr four-step array
- **When:** `std::accumulate` with initial `0`
- **Then:** `total == 5`

### TC-02: Scenario 4 label in output
- **Given:** Normal execution
- **When:** Output line printed
- **Then:** stdout is `"Type Erasure Idiom | Scenario 4 | total=5\n"`

### TC-03: Lambda is compatible with `std::function<int(int, const Step&)>`
- **Given:** Lambda `[](int sum, const Step& s) { return sum + s.cost; }`
- **When:** Wrapped in `std::function` (hypothetical)
- **Then:** Compiles and produces the same result `5`

### TC-04: `std::accumulate` is a non-modifying sequence operation
- **Given:** `const`-qualified array elements
- **When:** Algorithm runs
- **Then:** Array contents unchanged after accumulation completes

### TC-05: Initial value type `int` prevents narrowing from `Step::cost`
- **Given:** `Step::cost` is `int`; initial value is `int`
- **When:** Accumulation proceeds
- **Then:** No narrowing conversion; arithmetic is `int + int = int`

### TC-06: Scenario 4 and Scenario 5 differ only in label
- **Given:** Both example-4.cpp and example-5.cpp
- **When:** Diff applied
- **Then:** Only `"Scenario 4"` vs `"Scenario 5"` substring differs

## Edge Cases
- Negative initial accumulator: final total shifts by that amount
- Cost values causing `total == 0`: possible with mixed signs
- Costs `{5, 0, 0, 0}`: total `5`
- Very long range (hypothetical): linear time; no recursion, no stack overflow

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Type Erasure Idiom | Scenario 4 | total=5\n"`
- `main` returns `0`
