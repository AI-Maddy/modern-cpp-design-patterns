# Test Plan: example-4

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 4 of the Named Constructor idiom context with the standard `Step`-accumulation pipeline. The `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}` is reduced by a stateless empty-capture lambda and printed with a `"Scenario 4"` label. The lambda captures nothing and is therefore safe to use concurrently without data races, which is a property relevant to factory-style construction patterns.

### What to Test & How
- Assert `total == 5` for costs `{1, 1, 2, 1}` with initial value `0` (in-process value check).
- Capture stdout and assert the exact string `"Named Constructor Idiom | Scenario 4 | total=5"` (stdout capture).
- Verify the lambda has an empty capture list, making it thread-safe and reusable without shared state (code-inspection property).
- Confirm `Step{2}` is the maximum-cost element: removing it reduces the total to `3`.
- Test that `const int total` prevents any accidental post-computation mutation (compile-time property).

### How the Test Cases Were Developed
TC-01 is the primary correctness case. TC-02 validates the Scenario 4 label. TC-03 exploits the empty capture property to confirm thread-safety, which is relevant to the Named Constructor idiom's use in multi-threaded factory scenarios. TC-04 identifies the `Step{2}` element as the highest-cost boundary case and confirms its removal is detectable. TC-05 and TC-06 confirm `const`-correctness and determinism across re-runs.

## Overview
Demonstrates Scenario 4 of the Named Constructor idiom through the Step-cost accumulation pipeline, printing the labeled result.

## Unit Under Test
- **File:** `example-4.cpp`
- **Pattern:** Named Constructor Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Total of {1,1,2,1} is 5
- **Given:** `constexpr std::array<Step,4>`
- **When:** Accumulated with initial `0`
- **Then:** `total == 5`

### TC-02: Output includes Scenario 4 label
- **Given:** Normal execution
- **When:** cout runs
- **Then:** stdout is `"Named Constructor Idiom | Scenario 4 | total=5\n"`

### TC-03: Lambda captures nothing — safe to use concurrently
- **Given:** Empty capture list `[]`
- **When:** Multiple threads each call accumulate with the same lambda
- **Then:** No data races; lambda has no shared mutable state

### TC-04: `Step{2}` is the maximum cost element
- **Given:** Costs `{1, 1, 2, 1}`
- **When:** Max-element query (hypothetical `std::max_element`)
- **Then:** `Step{2}` is the greatest; its removal would reduce total to `3`

### TC-05: `const int total` proves the value is final
- **Given:** `const int total = ...`
- **When:** Any write to `total` attempted
- **Then:** Compile error; immutability is enforced

### TC-06: Scenario 4 output is consistent across re-runs
- **Given:** Deterministic code with no randomness
- **When:** Binary executed multiple times
- **Then:** stdout identical each time

## Edge Cases
- cost value `0`: total unaffected
- cost value `-5`: total decreases by `5`
- Extremely large cost (near `INT_MAX / 4`): risk of overflow
- Single-element array of `Step{5}`: total is `5`

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Named Constructor Idiom | Scenario 4 | total=5\n"`
- `main` returns `0`
