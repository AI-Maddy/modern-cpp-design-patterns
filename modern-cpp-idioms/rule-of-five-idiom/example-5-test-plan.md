# Test Plan: example-5

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 5 of the Rule of Five idiom context — the final scenario — accumulating four `Step::cost` values and printing the result with a `"Scenario 5"` label. The `Step` struct implicitly satisfies all five Rule-of-Five requirements: default constructor, copy constructor, copy assignment, move constructor, move assignment, and destructor are all implicitly provided by the compiler because `Step` has only a single `int cost` field with no user-declared special members.

### What to Test & How
- Assert `total == 5` for `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial value `0` (in-process value check).
- Capture stdout and assert the exact string `"Rule Of Five Idiom | Scenario 5 | total=5"` (stdout capture).
- Verify all six compiler-generated special members for `Step` are implicitly declared (type trait checks for trivial copy, move, and destruction).
- Confirm the lambda argument order `(sum, step)` matches the `std::accumulate` contract: first arg is the running total, second is the current element.
- Verify cross-scenario consistency: all five Rule-of-Five Idiom examples produce `total=5` (family-wide regression check).

### How the Test Cases Were Developed
TC-01 is the canonical correctness case. TC-02 validates the Scenario 5 label. TC-03 verifies that all five Rule-of-Five special members for `Step` are implicitly declared and trivial. TC-04 confirms the lambda argument order matches the `std::accumulate` `BinaryOperation` contract. TC-05 documents `const int total` as a read-only-intent marker. TC-06 establishes family-wide cross-scenario regression coverage.

## Overview
Demonstrates Scenario 5 of the Rule of Five idiom using the Step-accumulation pipeline with a Scenario-5-labeled stdout output.

## Unit Under Test
- **File:** `example-5.cpp`
- **Pattern:** Rule of Five Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Total equals 5 for {1,1,2,1}
- **Given:** Constexpr four-step array
- **When:** Accumulated with initial `0`
- **Then:** `total == 5`

### TC-02: Scenario 5 label in output
- **Given:** Normal completion
- **When:** Output printed
- **Then:** stdout is `"Rule Of Five Idiom | Scenario 5 | total=5\n"`

### TC-03: `Step` satisfies all five Rule-of-Five requirements trivially
- **Given:** Only one field `int cost`; no resources to manage
- **When:** Compiler generates special members
- **Then:** Destructor, copy constructor, copy assignment, move constructor, move assignment all trivial

### TC-04: Lambda argument order is `(sum, step)` matching `std::accumulate` contract
- **Given:** Lambda `[](int sum, const Step& s)`
- **When:** Called by `std::accumulate`
- **Then:** First arg is the running total; second is the current element — correct order

### TC-05: Declaring `total` with `const` documents the read-only intent
- **Given:** `const int total`
- **When:** Developer reads the code
- **Then:** Clear intent that value is final after computation; no post-processing mutation

### TC-06: All five Rule-of-Five examples produce `total=5`
- **Given:** example-1 through example-5
- **When:** All executed
- **Then:** All print `total=5`; only the scenario number in the label differs

## Edge Cases
- One step cost `5`, rest `0`: total `5`
- Step cost `-5`, one step cost `10`: total depends on remaining steps
- Using `std::accumulate` with a projector or transform requires C++20 `std::transform_reduce`
- Accumulating empty range returns initial value

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Rule Of Five Idiom | Scenario 5 | total=5\n"`
- `main` returns `0`
