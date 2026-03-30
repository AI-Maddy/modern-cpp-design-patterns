# Test Plan: example-2

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 2 of the RAII idiom context with the same `Step`-accumulation pipeline as Scenario 1, labelled `"Scenario 2"`. The lambda's result type `int` exactly matches the accumulator type deduced from the initial value `0`, and the `constexpr` array elements are read-only during accumulation, ensuring no aliasing or mutation — properties relevant to RAII's guarantee that acquired resources are not unintentionally modified.

### What to Test & How
- Assert `total == 5` for costs `{1, 1, 2, 1}` with initial value `0` (in-process value check).
- Capture stdout and assert the exact string `"Resource Acquisition Is Initialization Idiom | Scenario 2 | total=5"` (stdout capture).
- Verify the lambda result type `int` matches the accumulator type: no implicit conversion or narrowing (type-match check).
- Confirm the `constexpr` array elements are read-only: the lambda reads `s.cost` via const reference and cannot mutate `s`.
- Verify cross-scenario consistency: Scenario 2 produces the same `total=5` as Scenario 1 from identical data.

### How the Test Cases Were Developed
TC-01 is the canonical correctness case. TC-02 validates the Scenario 2 label. TC-03 checks lambda return type consistency with the accumulator type. TC-04 confirms `constexpr` read-only access. TC-05 tests that `<numeric>` is the only algorithm header required. TC-06 establishes cross-scenario consistency between Scenario 1 and Scenario 2.

## Overview
Demonstrates Scenario 2 of the RAII idiom using the Step-cost accumulation pipeline with a Scenario-2-labeled output.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** Resource Acquisition Is Initialization (RAII) Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Standard four-step total is 5
- **Given:** `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** Accumulated from `0`
- **Then:** `total == 5`

### TC-02: Scenario 2 label in stdout
- **Given:** Normal completion
- **When:** Output printed
- **Then:** stdout is `"Resource Acquisition Is Initialization Idiom | Scenario 2 | total=5\n"`

### TC-03: Lambda result type matches accumulator type
- **Given:** Both `sum` and `s.cost` are `int`
- **When:** `sum + s.cost` evaluated
- **Then:** Result is `int`; no implicit type conversion

### TC-04: Constexpr array elements are read-only
- **Given:** `constexpr std::array<Step, 4>`
- **When:** Lambda reads `s.cost`
- **Then:** Read succeeds; no write permitted (const ref in lambda)

### TC-05: `std::accumulate` in `<numeric>` is the only algorithm used
- **Given:** Only `<numeric>` and `<array>` and `<iostream>` are included
- **When:** Compiled
- **Then:** No other algorithm headers needed

### TC-06: Identical results to Scenario 1
- **Given:** Same cost data as example-1.cpp
- **When:** Both executed
- **Then:** Both print `total=5`; labels differ only in scenario number

## Edge Cases
- Cost `0`: no change to sum
- Cost `-1`: sum decremented
- Overflow risk when sum approaches `INT_MAX`
- Array of size `1`: `total == flow[0].cost`

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Resource Acquisition Is Initialization Idiom | Scenario 2 | total=5\n"`
- `main` returns `0`
