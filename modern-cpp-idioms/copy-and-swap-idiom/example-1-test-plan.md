# Test Plan: example-1

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 1 of the Copy-and-Swap idiom context by summing the `cost` fields of four `Step` objects with `std::accumulate`. The `Step` aggregate holds a single `int cost` member, and the lambda accumulator `[](int sum, const Step& s) { return sum + s.cost; }` adds each step's cost to a running total, producing an immutable `const int total` from a `constexpr` array.

### What to Test & How
- Assert that `std::accumulate` over `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial value `0` yields `total == 5` (unit-level in-process value check).
- Capture stdout and assert the exact line `"Copy And Swap Idiom | Scenario 1 | total=5"` (stdout capture).
- Verify the lambda reads `s.cost` correctly by inspecting the return value for known input combinations (isolated lambda unit test).
- Confirm all four elements are visited: substituting any element with a different cost changes the total by the difference (boundary sensitivity test).
- Verify the initial accumulator value of `0` does not bias the result (change to `10` and confirm result becomes `15`).

### How the Test Cases Were Developed
TC-01 is the primary happy-path case derived directly from the code's fixed data `{1, 1, 2, 1}`. TC-02 and TC-03 isolate two orthogonal correctness concerns — the initial value and the lambda's field access — by reasoning about what each parameter contributes to the final sum. TC-04 verifies range coverage using the fact that `std::accumulate` is inclusive of all elements between `begin()` and `end()`. TC-05 and TC-06 probe the output format and a simple cost-substitution scenario to confirm that the total changes predictably with the data.

## Overview
Demonstrates a simple cost-accumulation scenario for the Copy-and-Swap idiom by summing the `cost` fields of four `Step` objects using `std::accumulate` and printing the total.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Copy and Swap Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Correct total for the default four-step flow
- **Given:** A constexpr array of four `Step` objects with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with an initial value of `0` and the additive lambda
- **Then:** `total` equals `5` and `"total=5"` appears in stdout

### TC-02: Accumulate starts from the correct initial value of zero
- **Given:** The same four-step array and initial value `0`
- **When:** Accumulation runs
- **Then:** The result is exactly `0 + 1 + 1 + 2 + 1 = 5`; changing the initial value to `10` would yield `15`

### TC-03: Lambda correctly reads the `cost` field
- **Given:** A `Step` with `cost = 2`
- **When:** The lambda `[](int sum, const Step& s) { return sum + s.cost; }` is invoked
- **Then:** The returned value equals `sum + 2`

### TC-04: Array iteration covers all elements
- **Given:** A four-element array
- **When:** `std::accumulate` iterates from `begin()` to `end()`
- **Then:** All four elements contribute; none are skipped

### TC-05: Output label is correct for Scenario 1
- **Given:** The program executes successfully
- **When:** `std::cout` is reached
- **Then:** Output matches exactly `"Copy And Swap Idiom | Scenario 1 | total=5\n"`

### TC-06: Scenario with uniform costs sums correctly
- **Given:** An alternative array where all `Step::cost == 1` (four steps)
- **When:** Accumulation is applied
- **Then:** `total` equals `4`

## Edge Cases
- Single-element array: `std::accumulate` should return `0 + cost[0]`
- Zero-cost steps: accumulation of all zeros returns `0`
- Negative cost values: accumulator handles signed subtraction correctly
- Empty array (begin == end): returns the initial value `0` unchanged

## Expected Outputs / Assertions
- `total == 5` for `{1, 1, 2, 1}`
- stdout line: `"Copy And Swap Idiom | Scenario 1 | total=5"`
- Return value of `main` is `0`
- Lambda does not modify the `Step` objects (const-ref parameter)
