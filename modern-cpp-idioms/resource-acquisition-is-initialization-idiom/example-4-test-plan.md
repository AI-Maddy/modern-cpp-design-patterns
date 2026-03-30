# Test Plan: example-4

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 4 of the RAII idiom context with the standard `Step`-accumulation pipeline, labelled `"Scenario 4"`. The `Step` struct is trivially default-constructible — meaning it can be zero-initialised without a user-defined constructor — and the lambda temporary passed to `std::accumulate` is copied or moved into the algorithm's internal implementation, with no dangling references.

### What to Test & How
- Assert `total == 5` for costs `{1, 1, 2, 1}` with initial value `0` (in-process value check).
- Capture stdout and assert the exact string `"Resource Acquisition Is Initialization Idiom | Scenario 4 | total=5"` (stdout capture).
- Verify `Step` is trivially default-constructible: `std::is_trivially_default_constructible<Step>::value == true` (type trait check).
- Confirm the lambda temporary is safely passed by value to `std::accumulate`: no dangling reference possible.
- Test cross-scenario consistency between Scenarios 4 and 5: both produce `total=5` with only the label differing.

### How the Test Cases Were Developed
TC-01 is the canonical correctness case. TC-02 validates the Scenario 4 label. TC-03 tests `Step`'s trivial default-constructibility, which is a type property relevant to RAII resource-holder design. TC-04 confirms safe lambda passing semantics. TC-05 verifies that `<numeric>` provides `std::accumulate`. TC-06 establishes Scenarios 4–5 cross-consistency.

## Overview
Demonstrates Scenario 4 of the RAII idiom with the Step-accumulation pipeline and a Scenario-4-labeled output.

## Unit Under Test
- **File:** `example-4.cpp`
- **Pattern:** Resource Acquisition Is Initialization (RAII) Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Costs {1,1,2,1} accumulate to 5
- **Given:** Standard constexpr array
- **When:** Accumulated with initial `0`
- **Then:** `total == 5`

### TC-02: Scenario 4 label correct
- **Given:** Normal completion
- **When:** cout executes
- **Then:** stdout is `"Resource Acquisition Is Initialization Idiom | Scenario 4 | total=5\n"`

### TC-03: `Step` struct is trivially default-constructible
- **Given:** `struct Step { int cost; }`
- **When:** `std::is_trivially_default_constructible<Step>::value` evaluated
- **Then:** `true`

### TC-04: Lambda is passed by value to `std::accumulate`
- **Given:** Lambda temporary passed as argument
- **When:** `std::accumulate` called
- **Then:** Lambda is copied or moved into the algorithm; no dangling reference

### TC-05: The `<numeric>` header provides `std::accumulate`
- **Given:** `#include <numeric>` present
- **When:** Compiled
- **Then:** `std::accumulate` is available; no additional includes needed

### TC-06: Scenarios 4 and 5 differ only in label
- **Given:** example-4.cpp and example-5.cpp
- **When:** Diff applied
- **Then:** Only `"Scenario 4"` vs `"Scenario 5"` differs

## Edge Cases
- Removing `Step{2}` from the array: total becomes `3`
- Changing all costs to `2`: total becomes `8`
- Using `long` as accumulator type (hypothetical): result is `5L`
- Reversed iterator range: undefined behaviour; must use `begin` before `end`

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Resource Acquisition Is Initialization Idiom | Scenario 4 | total=5\n"`
- `main` returns `0`
