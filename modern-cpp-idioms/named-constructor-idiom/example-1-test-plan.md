# Test Plan: example-1

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 1 of the Named Constructor idiom context by accumulating `Step::cost` values from a `constexpr std::array<Step, 4>` using `std::accumulate` and a stateless lambda. The `Step` aggregate is constructed via brace initialisation `Step{1}` — a form that mirrors the Named Constructor idiom's intent of clear, unambiguous object creation — and the accumulated `const int total` is printed with a `"Scenario 1"` label.

### What to Test & How
- Assert `total == 5` for `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial accumulator `0` (in-process value check).
- Capture stdout and assert the exact line `"Named Constructor Idiom | Scenario 1 | total=5"` (stdout capture).
- Verify the lambda correctly reads `s.cost`: for `sum=3, Step{cost=2}`, the lambda returns `5` (isolated lambda test).
- Confirm all four array elements are visited exactly once by `std::accumulate` (range coverage test).
- Test sensitivity to a cost substitution: replacing `Step{2}` with `Step{3}` should change `total` to `6`.

### How the Test Cases Were Developed
TC-01 is the primary correctness case from fixed data. TC-02 validates the exact Scenario 1 label. TC-03 isolates the lambda's field-access arithmetic independently of the array. TC-04 verifies full element coverage. TC-05 confirms the initial accumulator value `0` is the identity element for addition. TC-06 introduces a single-element substitution to confirm the linear cost sensitivity.

## Overview
Demonstrates Scenario 1 of the Named Constructor idiom using a `Step`-array cost accumulation, printing the labeled total sum to stdout.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Named Constructor Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Accumulation of {1,1,2,1} gives total=5
- **Given:** `constexpr std::array<Step,4> flow{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate(flow.begin(), flow.end(), 0, lambda)`
- **Then:** `total == 5`

### TC-02: Correct Scenario 1 label in output
- **Given:** Normal execution
- **When:** `std::cout` runs
- **Then:** stdout is `"Named Constructor Idiom | Scenario 1 | total=5\n"`

### TC-03: Lambda reads `Step::cost` correctly
- **Given:** `Step{cost=2}` as second argument
- **When:** Lambda `[](int sum, const Step& s) { return sum + s.cost; }` invoked with `sum=3`
- **Then:** Returns `5`

### TC-04: All array elements are visited exactly once
- **Given:** Four distinct steps
- **When:** `std::accumulate` traverses `[begin, end)`
- **Then:** Lambda is called four times; each element contributes once

### TC-05: Initial accumulator value is exactly 0
- **Given:** Third argument to `std::accumulate` is `0`
- **When:** First lambda call receives `sum=0`
- **Then:** First partial result is `0 + 1 = 1`

### TC-06: Replacing one step changes the total predictably
- **Given:** Replace `Step{2}` with `Step{3}`
- **When:** Accumulated
- **Then:** `total == 6`

## Edge Cases
- All-zero costs: total is `0`
- One cost equals `INT_MAX`: overflow risk with other costs
- Array of size `0`: total equals initial value `0`
- Reordering the steps: total unchanged (addition commutes)

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Named Constructor Idiom | Scenario 1 | total=5\n"`
- `main` returns `0`
