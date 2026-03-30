# Test Plan: example-4

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 4 of the Pimpl idiom context with the standard `Step`-accumulation pipeline. The `std::accumulate` template is instantiated with the iterator type of `std::array<Step,4>`, `int` as the accumulator type, and the stateless lambda as the `BinaryOp`. The `std::array::begin()` iterator is a random-access iterator pointing to the first `Step`, and `end()` marks the past-the-end position — dereferencing `end()` is undefined behaviour and must never occur.

### What to Test & How
- Assert `total == 5` for the canonical cost array with initial value `0` (in-process value check).
- Capture stdout and assert the exact string `"Pimpl Idiom | Scenario 4 | total=5"` (stdout capture).
- Verify the lambda's binary op type signature: accumulator type is `int`, no narrowing conversion from `Step::cost`.
- Confirm `flow.begin()` and `flow.end()` produce a valid, non-overlapping range for `std::accumulate`.
- Verify that example-4.cpp and example-5.cpp produce the same total and differ only in label.

### How the Test Cases Were Developed
TC-01 is the canonical correctness case. TC-02 validates the Scenario 4 label. TC-03 checks the lambda's binary op type signature for template instantiation correctness. TC-04 and TC-05 verify the `begin()` and `end()` iterator semantics for the `constexpr std::array`. TC-06 confirms cross-scenario consistency between Scenarios 4 and 5.

## Overview
Demonstrates Scenario 4 of the Pimpl idiom using the Step-accumulation pattern and a Scenario-4-labeled stdout line.

## Unit Under Test
- **File:** `example-4.cpp`
- **Pattern:** Pimpl Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Sum of costs {1,1,2,1} is 5
- **Given:** Standard cost array
- **When:** `std::accumulate` called
- **Then:** `total == 5`

### TC-02: Scenario 4 label in output
- **Given:** Program finishes
- **When:** cout line executes
- **Then:** stdout is `"Pimpl Idiom | Scenario 4 | total=5\n"`

### TC-03: Lambda binary op type signature
- **Given:** `std::accumulate<Iter, int, BinaryOp>`
- **When:** Template instantiated
- **Then:** Accumulator type is `int`; no narrowing or widening conversions

### TC-04: `std::array::begin()` returns a pointer-like iterator
- **Given:** `constexpr std::array<Step, 4> flow`
- **When:** `flow.begin()` called
- **Then:** Returns a random-access iterator to the first element

### TC-05: `std::array::end()` marks the past-the-end position
- **Given:** Four-element array
- **When:** `flow.end()` used
- **Then:** Points past the fourth element; dereferencing is undefined behaviour

### TC-06: Example 4 and Example 5 produce the same total
- **Given:** Both example-4.cpp and example-5.cpp
- **When:** Run
- **Then:** Both print `total=5`; label differs only in scenario number

## Edge Cases
- Overflow at third element when costs are large: UB
- Underflow via all-negative costs: valid but total is negative
- Step cost equal to `0`: neutral contribution to sum
- Replacing `Step{2}` with `Step{2,3}` (hypothetical extra field): compile error without matching aggregate

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Pimpl Idiom | Scenario 4 | total=5\n"`
- `main` returns `0`
