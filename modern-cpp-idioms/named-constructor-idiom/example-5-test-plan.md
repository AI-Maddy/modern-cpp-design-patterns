# Test Plan: example-5

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 5 of the Named Constructor idiom context — the final entry in the five-scenario family — accumulating `Step::cost` values via `std::accumulate` and printing the result with a `"Scenario 5"` label. The `std::accumulate` template deduces the accumulator type as `int` from the third argument `0`, and the lambda's return type also resolves to `int`, ensuring no implicit widening to `long` or other types.

### What to Test & How
- Assert `total == 5` for the canonical cost array `{1, 1, 2, 1}` with initial value `0` (in-process value check).
- Capture stdout and assert the exact string `"Named Constructor Idiom | Scenario 5 | total=5"` (stdout capture).
- Verify `std::accumulate` template parameter `T` is deduced as `int` (not widened to `long`): `decltype(total) == int` (type deduction check).
- Confirm the lambda is a pure function: its result depends solely on `sum` and `s.cost`, with no side effects.
- Test cross-scenario consistency: all five Named Constructor Idiom examples produce `total=5` from the same data.

### How the Test Cases Were Developed
TC-01 is the canonical correctness case. TC-02 validates the Scenario 5 label. TC-03 probes `std::accumulate` template-argument deduction to ensure the accumulator type is `int` as expected from the third argument. TC-04 and TC-05 confirm lambda purity and the normal-exit flushing behaviour of `std::cout` with `"\n"`. TC-06 establishes cross-scenario regression coverage confirming all five scenarios are functionally equivalent.

## Overview
Demonstrates Scenario 5 of the Named Constructor idiom with the Step accumulation pipeline and a Scenario-5-labeled stdout output.

## Unit Under Test
- **File:** `example-5.cpp`
- **Pattern:** Named Constructor Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Costs {1,1,2,1} sum to 5
- **Given:** Standard constexpr array
- **When:** Accumulated from `0`
- **Then:** `total == 5`

### TC-02: Scenario 5 label in output
- **Given:** Program runs
- **When:** `std::cout` writes
- **Then:** stdout is `"Named Constructor Idiom | Scenario 5 | total=5\n"`

### TC-03: Lambda is a pure function of its arguments
- **Given:** Lambda reads only `sum` and `s.cost`
- **When:** Called for each step
- **Then:** Result depends solely on inputs; no side effects

### TC-04: `std::accumulate` template instantiation resolves to `int` accumulator
- **Given:** Third argument is `int` literal `0`
- **When:** Template parameter `T` deduced
- **Then:** Accumulator type is `int`; no implicit widening to `long`

### TC-05: Output flush happens on program exit
- **Given:** `"\n"` used (not `std::endl`)
- **When:** Program terminates normally
- **Then:** Standard library flushes `std::cout` on exit; output is visible

### TC-06: Test across all five scenarios confirms identical behaviour
- **Given:** All five example files under Named Constructor Idiom
- **When:** All executed
- **Then:** All print `total=5`; scenario index in label is the sole distinction

## Edge Cases
- Swapping `Step{2}` with `Step{10}`: total becomes `13`
- Negative initial accumulator: final total is `initial + 5`
- Empty array (hypothetical): total equals the initial value `0`
- Float costs: `std::accumulate` may lose precision for large floats

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Named Constructor Idiom | Scenario 5 | total=5\n"`
- `main` returns `0`
