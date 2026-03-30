# Test Plan: example-1

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 1 of the NVI idiom context by accumulating `Step::cost` values from a `constexpr std::array<Step, 4>` using `std::accumulate` with a stateless lambda. The lambda's `const Step&` parameter is the single access path to each element's `cost` field — a clean single-interface principle aligned with NVI — and the accumulated result is printed with a `"Scenario 1"` label.

### What to Test & How
- Assert `total == 5` for `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial value `0` (in-process value check).
- Capture stdout and assert the exact string `"Non Virtual Interface Idiom | Scenario 1 | total=5"` (stdout capture).
- Verify the lambda correctly adds `Step::cost` to the running sum: `sum=0, Step{1}` returns `1` (isolated lambda test).
- Confirm all four array elements are visited: `std::accumulate` iterates the full `[begin, end)` range.
- Test `const int total` immutability: no assignment to `total` is possible after initialisation (compile-time property).

### How the Test Cases Were Developed
TC-01 is the canonical correctness case. TC-02 validates the Scenario 1 label. TC-03 isolates the lambda arithmetic for a simple known-input check. TC-04 confirms full range coverage. TC-05 and TC-06 probe immutability and determinism, which are properties important in the NVI context where enforced invariants must not be bypassed.

## Overview
Demonstrates Scenario 1 of the NVI idiom by accumulating `Step::cost` fields from a fixed array and printing the labeled sum.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Non-Virtual Interface (NVI) Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: {1,1,2,1} sums to 5
- **Given:** Constexpr four-element array
- **When:** `std::accumulate` with initial `0`
- **Then:** `total == 5`

### TC-02: Scenario 1 label in output
- **Given:** Program completes normally
- **When:** `std::cout` runs
- **Then:** stdout is `"Non Virtual Interface Idiom | Scenario 1 | total=5\n"`

### TC-03: Lambda adds `Step::cost` to running total correctly
- **Given:** Partial sum `0` and `Step{1}`
- **When:** Lambda invoked
- **Then:** Returns `1`

### TC-04: All four elements processed
- **Given:** Four-element array
- **When:** Full range `[begin, end)` passed
- **Then:** Lambda called exactly four times

### TC-05: `total` is `const int` — immutable after assignment
- **Given:** Declaration `const int total = std::accumulate(...)`
- **When:** Any subsequent write attempted
- **Then:** Compile error

### TC-06: Rerun gives identical output
- **Given:** Deterministic code
- **When:** Program executed twice
- **Then:** stdout identical both times

## Edge Cases
- Zero-cost step: total unchanged by that element
- All costs identical: total = n * cost
- Negative costs: valid but total can go below zero
- Initial accumulator value other than `0`: shifts result

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Non Virtual Interface Idiom | Scenario 1 | total=5\n"`
- `main` returns `0`
