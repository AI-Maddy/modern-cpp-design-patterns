# Test Plan: example-2

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 2 of the Perfect Forwarding idiom context with the same `Step`-accumulation pipeline as Scenario 1, labelled `"Scenario 2"`. The `Step{2}` element contributes the largest single increment (`+2`) of any element in `{1, 1, 2, 1}`, so removing it drops the total by `2` — a key boundary observation. The lambda's empty capture list ensures it can be used as a plain function pointer, consistent with the Perfect Forwarding principle of transparent argument passing.

### What to Test & How
- Assert `total == 5` for costs `{1, 1, 2, 1}` with initial value `0` (in-process value check).
- Capture stdout and assert the exact string `"Perfect Forwarding Idiom | Scenario 2 | total=5"` (stdout capture).
- Verify the lambda has no captured state (empty `[]` capture list): it can be converted to a function pointer.
- Trace sequential partial sums `1, 2, 4, 5` to confirm the left-to-right accumulation order.
- Test the `Step{2}` boundary: replacing it with `Step{0}` should reduce `total` to `3`.

### How the Test Cases Were Developed
TC-01 is the canonical correctness case. TC-02 validates the Scenario 2 label. TC-03 tests the empty-capture property. TC-04 traces partial sums to verify order. TC-05 confirms the `std::accumulate` return type matches `int`. TC-06 focuses on `Step{2}` as the highest-cost element and tests the impact of reducing it to zero, which is the most sensitive cost-substitution boundary.

## Overview
Demonstrates Scenario 2 of the Perfect Forwarding idiom using the Step-accumulation pipeline with a Scenario-2-labeled output.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** Perfect Forwarding Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Total is 5 for {1,1,2,1}
- **Given:** Standard four-element array
- **When:** `std::accumulate` applied
- **Then:** `total == 5`

### TC-02: Scenario 2 label is printed
- **Given:** Program completes normally
- **When:** `std::cout` executed
- **Then:** stdout is `"Perfect Forwarding Idiom | Scenario 2 | total=5\n"`

### TC-03: Lambda does not capture any variable
- **Given:** Empty capture list `[]`
- **When:** Lambda constructed
- **Then:** Size is minimal; no closure state stored

### TC-04: Accumulation proceeds step by step
- **Given:** Steps `{1, 1, 2, 1}`
- **When:** Processed sequentially
- **Then:** Running totals `1, 2, 4, 5`

### TC-05: Result type of `std::accumulate` is same as initial value type
- **Given:** Initial value is `int 0`
- **When:** Template deduced
- **Then:** Return type is `int`

### TC-06: `Step{2}` contributes the largest single increment
- **Given:** Costs `{1, 1, 2, 1}`
- **When:** Per-element contributions analysed
- **Then:** `Step{2}` adds `2`, all others add `1` each; removing `Step{2}` drops total by `2`

## Edge Cases
- Replacing `Step{2}` with `Step{0}`: total becomes `3`
- All costs `1`: total is `4`
- Overflow with large costs: UB in C++
- Using `std::reduce` (C++17): same result for positive values; order-independent

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Perfect Forwarding Idiom | Scenario 2 | total=5\n"`
- `main` returns `0`
