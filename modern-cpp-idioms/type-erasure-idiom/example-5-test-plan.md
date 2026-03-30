# Test Plan: example-5

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 5 of the Type Erasure idiom context — the final entry — accumulating four `Step::cost` values and printing the result with a `"Scenario 5"` label. The compiler generates a unique closure type for the lambda with `operator()(int, const Step&) -> int`, effectively erasing the lambda's identity behind the `BinaryOperation` concept. All cost values in `{1, 1, 2, 1}` are non-negative, so the running sum is strictly positive throughout the fold.

### What to Test & How
- Assert `total == 5` for `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial value `0` (in-process value check).
- Capture stdout and assert the exact string `"Type Erasure Idiom | Scenario 5 | total=5"` (stdout capture).
- Verify the lambda has a compiler-generated closure type with `operator()(int, const Step&) -> int` (closure type inspection).
- Confirm all cost values are non-negative: the running sum is strictly positive after each step.
- Verify cross-scenario consistency: all five Type Erasure Idiom examples produce `total=5` (family-wide regression check).

### How the Test Cases Were Developed
TC-01 is the canonical correctness case. TC-02 validates the Scenario 5 label. TC-03 focuses on the compiler-generated closure type — the lambda's type-erased callable identity. TC-04 confirms non-negative costs yield a strictly positive running sum. TC-05 verifies `const int total` prevents post-computation mutation. TC-06 establishes family-wide cross-scenario regression coverage.

## Overview
Demonstrates Scenario 5 of the Type Erasure idiom with the Step-accumulation pipeline and a Scenario-5-labeled stdout output.

## Unit Under Test
- **File:** `example-5.cpp`
- **Pattern:** Type Erasure Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Accumulated total is 5
- **Given:** `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` from initial `0`
- **Then:** `total == 5`

### TC-02: Scenario 5 label in output
- **Given:** Normal execution
- **When:** cout executes
- **Then:** stdout is `"Type Erasure Idiom | Scenario 5 | total=5\n"`

### TC-03: Lambda is a callable object with `operator()`
- **Given:** Lambda defined inline
- **When:** Passed to `std::accumulate`
- **Then:** Compiler generates a unique closure type with `operator()(int, const Step&) -> int`

### TC-04: All aggregated cost values remain non-negative in this example
- **Given:** Costs `{1, 1, 2, 1}`
- **When:** Verified
- **Then:** All values `>= 1`; no negative contributions; sum is strictly positive

### TC-05: `const int total` ensures compile-time detection of unintended mutation
- **Given:** `const int total`
- **When:** Any attempt to reassign `total` after declaration
- **Then:** Compile error; no runtime guard needed

### TC-06: Scenarios 1–5 under Type Erasure Idiom all produce `total=5`
- **Given:** All five example files in this directory
- **When:** Each compiled and run
- **Then:** All print `total=5`; only the scenario label number differs

## Edge Cases
- Reordering steps: result unchanged (commutative addition)
- Steps `{2, 2, 1, 0}`: total `5` — same result from different distribution
- Adding `Step{0}` to the array: total unchanged
- Negative costs with compensating positives: net sum still `5`

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Type Erasure Idiom | Scenario 5 | total=5\n"`
- `main` returns `0`
