# Test Plan: example-1

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 1 of the Pimpl idiom context by accumulating `Step::cost` values from a `constexpr std::array<Step, 4>` using `std::accumulate`. The `Step` aggregate's `cost` field is the sole data member visible to the lambda — analogous to the Pimpl pattern's philosophy of exposing only what the caller needs — and the accumulated `const int total` is printed with a `"Scenario 1"` label.

### What to Test & How
- Assert `total == 5` for `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial value `0` (in-process value check).
- Capture stdout and assert the exact string `"Pimpl Idiom | Scenario 1 | total=5"` (stdout capture).
- Verify the lambda correctly extracts `cost`: for `sum=2, Step{cost=3}`, the lambda returns `5` (isolated arithmetic test).
- Confirm all four array elements are visited: the full `[begin, end)` range is traversed.
- Test that replacing `Step{2}` with `Step{5}` produces `total == 8` (cost-substitution sensitivity test).

### How the Test Cases Were Developed
TC-01 is the primary correctness case from fixed data. TC-02 validates the Scenario 1 label. TC-03 isolates the lambda's field-access arithmetic with known inputs. TC-04 confirms full element coverage. TC-05 proves `const int total` immutability at compile time. TC-06 introduces a cost substitution (`Step{2}` → `Step{5}`) to verify the total's linear sensitivity.

## Overview
Demonstrates Scenario 1 of the Pimpl idiom by accumulating `Step::cost` values from a fixed four-element array and printing the labeled result.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Pimpl Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Accumulation of {1,1,2,1} equals 5
- **Given:** `constexpr std::array<Step,4> flow{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` run with initial `0`
- **Then:** `total == 5`

### TC-02: Scenario 1 label printed
- **Given:** Normal completion
- **When:** `std::cout` executes
- **Then:** stdout is `"Pimpl Idiom | Scenario 1 | total=5\n"`

### TC-03: Lambda correctly extracts `cost` member
- **Given:** `Step{cost=3}` and running sum `2`
- **When:** Lambda invoked
- **Then:** Returns `5`

### TC-04: All four array elements are included in the sum
- **Given:** Four elements `{1, 1, 2, 1}`
- **When:** Full range processed
- **Then:** Lambda called four times; total is `5`

### TC-05: `const int total` is write-protected after initialisation
- **Given:** `const int total`
- **When:** Any post-init write attempted
- **Then:** Compile-time error

### TC-06: Non-2 step cost can be swapped to test sensitivity
- **Given:** Replace `Step{2}` with `Step{5}`
- **When:** Accumulated
- **Then:** `total == 8`

## Edge Cases
- Costs all negative: total is negative
- Empty array: total is `0`
- Cost `INT_MAX` alone: total is `INT_MAX` (no overflow with single element)
- Initial value `100`: total becomes `105`

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Pimpl Idiom | Scenario 1 | total=5\n"`
- `main` returns `0`
