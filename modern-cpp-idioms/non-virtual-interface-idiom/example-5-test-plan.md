# Test Plan: example-5

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 5 of the NVI idiom context — the final scenario in the five-entry family — accumulating `Step::cost` values from a `constexpr` array using `std::accumulate`. The lambda's accumulator is passed by value from one invocation to the next inside `std::accumulate`, so the previous accumulator value is unaffected after each call, and the result is assigned once to `const int total` before being printed with a `"Scenario 5"` label.

### What to Test & How
- Assert `total == 5` for `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial value `0` (in-process value check).
- Capture stdout and assert the exact string `"Non Virtual Interface Idiom | Scenario 5 | total=5"` (stdout capture).
- Verify the lambda is invoked exactly four times for a four-element range (iteration count check).
- Confirm the accumulator is passed by value to each lambda call: the previous accumulator is not modified in place.
- Verify cross-scenario consistency: all five NVI Idiom examples produce `total=5` from the same cost data.

### How the Test Cases Were Developed
TC-01 is the primary correctness case. TC-02 validates the Scenario 5 label. TC-03 confirms the iteration count matches the array size. TC-04 and TC-05 probe `const int total` immutability and the by-value accumulator passing semantics. TC-06 establishes cross-scenario regression coverage for the full five-scenario family.

## Overview
Demonstrates Scenario 5 of the NVI idiom with the Step-accumulation pipeline and a Scenario-5-labeled output line to stdout.

## Unit Under Test
- **File:** `example-5.cpp`
- **Pattern:** Non-Virtual Interface (NVI) Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Four-step sum equals 5
- **Given:** `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** Accumulated from initial value `0`
- **Then:** `total == 5`

### TC-02: Scenario 5 label appears in stdout
- **Given:** Normal completion
- **When:** Output line printed
- **Then:** stdout is `"Non Virtual Interface Idiom | Scenario 5 | total=5\n"`

### TC-03: Lambda invoked exactly four times for four elements
- **Given:** Four-element array
- **When:** `std::accumulate` traverses full range
- **Then:** Lambda called four times; no element skipped

### TC-04: Accumulator is passed by value to each lambda call
- **Given:** `std::accumulate` semantics
- **When:** Lambda modifies return value
- **Then:** Previous accumulator value is unaffected; next call receives updated value

### TC-05: `const int total` prevents incorrect post-computation changes
- **Given:** `const int total`
- **When:** Code review
- **Then:** No assignment to `total` after initialisation is possible

### TC-06: Scenarios 1–5 of NVI produce identical output modulo label
- **Given:** All five example files
- **When:** All compiled and run
- **Then:** All print `total=5`; only the scenario index differs

## Edge Cases
- One element with `cost = 5`: total equals `5` directly
- All elements with `cost = 0`: total equals `0`
- Fractional costs (hypothetical): `int` truncates; consider using `double`
- Large array: `std::accumulate` scales linearly

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Non Virtual Interface Idiom | Scenario 5 | total=5\n"`
- `main` returns `0`
