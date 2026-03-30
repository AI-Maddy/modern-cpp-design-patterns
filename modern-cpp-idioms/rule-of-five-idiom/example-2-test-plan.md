# Test Plan: example-2

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 2 of the Rule of Five idiom context with the same `Step`-accumulation pipeline as Scenario 1, labelled `"Scenario 2"`. The stateless lambda is copyable and movable (having an empty capture list), and `Step` objects are not modified during accumulation because the lambda uses `const Step&`. These properties confirm that the Rule-of-Five-generated copy/move operations for `Step` are never needed during `std::accumulate`.

### What to Test & How
- Assert `total == 5` for costs `{1, 1, 2, 1}` with initial value `0` (in-process value check).
- Capture stdout and assert the exact string `"Rule Of Five Idiom | Scenario 2 | total=5"` (stdout capture).
- Verify the lambda is copyable and movable: it can be passed by value to `std::accumulate` without error.
- Confirm `Step` objects are not modified during accumulation: `const Step&` in the lambda prevents any writes.
- Verify `total == 5` is the sum of `1+1+2+1 = 5` with initial value `0`.

### How the Test Cases Were Developed
TC-01 is the canonical correctness case. TC-02 validates the Scenario 2 label. TC-03 tests lambda copy/move semantics explicitly, as this is relevant to the Rule of Five context. TC-04 confirms the accumulation with initial value `0`. TC-05 checks that `Step` objects are not modified. TC-06 verifies that stdout is the correct output stream and is redirectable.

## Overview
Demonstrates Scenario 2 of the Rule of Five idiom with the Step-cost accumulation pipeline and a Scenario-2-labeled stdout output.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** Rule of Five Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Total for {1,1,2,1} is 5
- **Given:** Standard four-step array
- **When:** Accumulated from `0`
- **Then:** `total == 5`

### TC-02: Scenario 2 label correct
- **Given:** Normal completion
- **When:** Output printed
- **Then:** stdout is `"Rule Of Five Idiom | Scenario 2 | total=5\n"`

### TC-03: Lambda is copyable and movable
- **Given:** Stateless lambda
- **When:** Passed by value to `std::accumulate`
- **Then:** Implicitly copied/moved; no error

### TC-04: Accumulation with initial 0 gives true sum
- **Given:** Initial value `0`
- **When:** Four steps added
- **Then:** Sum is `1+1+2+1 = 5`

### TC-05: `Step` objects are not modified during accumulation
- **Given:** `const Step&` in lambda
- **When:** `std::accumulate` runs
- **Then:** Original `Step` objects are unchanged

### TC-06: Output to stdout, not to a file or pipe
- **Given:** `std::cout <<`
- **When:** Executed in terminal
- **Then:** Output appears on stdout; redirectable via `>`

## Edge Cases
- Very large negative sum: no lower bound check in `int` accumulator
- Using `printf` instead of `cout` (hypothetical): output format must match exactly
- Multiple runs in the same process (hypothetical): `total` is local; no cross-run contamination
- Parallel accumulation (hypothetical): `std::accumulate` is single-threaded

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Rule Of Five Idiom | Scenario 2 | total=5\n"`
- `main` returns `0`
