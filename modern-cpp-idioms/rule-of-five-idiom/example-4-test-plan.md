# Test Plan: example-4

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 4 of the Rule of Five idiom context with the standard `Step`-accumulation pipeline, labelled `"Scenario 4"`. The `Step` struct has a trivially destructible type — `std::is_trivially_destructible<Step>::value == true` — and `std::accumulate` does not invoke move semantics on `Step` because the lambda reads only via `const Step&`. This confirms that no Rule-of-Five-generated move or copy operations for `Step` are exercised during the accumulation.

### What to Test & How
- Assert `total == 5` for costs `{1, 1, 2, 1}` with initial value `0` (in-process value check).
- Capture stdout and assert the exact string `"Rule Of Five Idiom | Scenario 4 | total=5"` (stdout capture).
- Verify `Step` is trivially destructible: `std::is_trivially_destructible<Step>::value == true` (type trait check).
- Confirm no move-construction of `Step` objects occurs during accumulation: the lambda reads via `const Step&` (read-only access verification).
- Verify the initial value `0` is the additive identity: changing it to `N` yields `N + 5`.

### How the Test Cases Were Developed
TC-01 is the canonical correctness case. TC-02 validates the Scenario 4 label. TC-03 tests `Step`'s trivial destructibility, a Rule-of-Five property. TC-04 confirms the absence of `Step` move-construction during accumulation. TC-05 probes the additive identity of the initial value. TC-06 confirms cross-scenario consistency between Scenarios 4 and 5.

## Overview
Demonstrates Scenario 4 of the Rule of Five idiom with the Step-accumulation pattern and a Scenario-4-labeled output line.

## Unit Under Test
- **File:** `example-4.cpp`
- **Pattern:** Rule of Five Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Total of {1,1,2,1} is 5
- **Given:** Standard constexpr array
- **When:** Accumulated from `0`
- **Then:** `total == 5`

### TC-02: Scenario 4 label in output
- **Given:** Normal execution
- **When:** cout runs
- **Then:** stdout is `"Rule Of Five Idiom | Scenario 4 | total=5\n"`

### TC-03: `Step` is a trivially destructible type
- **Given:** `struct Step { int cost; }`
- **When:** `std::is_trivially_destructible<Step>::value` evaluated
- **Then:** `true`; no custom destructor

### TC-04: Accumulation does not use move semantics on `Step`
- **Given:** `const Step& s` in lambda
- **When:** Lambda processes each element
- **Then:** No move-construction of `Step` objects; only read access

### TC-05: Initial value `0` is appropriate for addition
- **Given:** Additive identity is `0`
- **When:** Accumulation starts at `0`
- **Then:** Result is the true sum; changing initial to `N` yields `N + 5`

### TC-06: Scenarios 4 and 5 have the same logic, different label
- **Given:** example-4.cpp and example-5.cpp
- **When:** Compared
- **Then:** Only `"Scenario 4"` vs `"Scenario 5"` differs

## Edge Cases
- Cost negative but sum still positive: e.g., `{-1, 3, 2, 1}` gives `total=5`
- All elements zero: `total == 0`
- Very large positive cost: overflow risk for integer accumulator
- Replacing array with a vector (hypothetical): `std::accumulate` works identically

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Rule Of Five Idiom | Scenario 4 | total=5\n"`
- `main` returns `0`
