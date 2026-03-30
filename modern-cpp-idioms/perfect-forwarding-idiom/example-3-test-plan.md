# Test Plan: example-3

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 3 of the Perfect Forwarding idiom context by accumulating four `Step::cost` values and printing the total with a `"Scenario 3"` label. The lambda `[](int, const Step&) -> int` satisfies the `BinaryOperation` contract required by `std::accumulate` with no implicit narrowing or conversion, and the `constexpr` array ensures the input data is immutable — consistent with the forwarding principle of passing data through without alteration.

### What to Test & How
- Assert `total == 5` for the canonical cost array with initial value `0` (in-process value check).
- Capture stdout and assert the exact string `"Perfect Forwarding Idiom | Scenario 3 | total=5"` (stdout capture).
- Verify the lambda satisfies the `BinaryOperation` contract: `(int, const Step&) -> int` with no implicit conversion (type-level check).
- Confirm `std::accumulate` does not modify the input range: the `constexpr` array is unchanged after the call.
- Verify the output uses `"\n"` (not `std::endl`) and confirm the single newline at end-of-line (format check).

### How the Test Cases Were Developed
TC-01 is the canonical correctness case. TC-02 validates the Scenario 3 label. TC-03 tests the `BinaryOperation` contract to ensure no implicit conversions are introduced. TC-04 confirms range immutability by exploiting the `constexpr` qualifier. TC-05 verifies no exceptions are possible. TC-06 checks the line-ending format for platform compatibility.

## Overview
Demonstrates Scenario 3 of the Perfect Forwarding idiom with the Step-cost pipeline, printing a Scenario-3-labeled total.

## Unit Under Test
- **File:** `example-3.cpp`
- **Pattern:** Perfect Forwarding Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Accumulation of {1,1,2,1} gives 5
- **Given:** Standard constexpr array
- **When:** `std::accumulate` called
- **Then:** `total == 5`

### TC-02: Scenario 3 label correct
- **Given:** Normal execution
- **When:** Output line printed
- **Then:** stdout is `"Perfect Forwarding Idiom | Scenario 3 | total=5\n"`

### TC-03: Lambda is a binary operation satisfying `std::accumulate` requirements
- **Given:** `[](int, const Step&) -> int`
- **When:** Passed to `std::accumulate`
- **Then:** Satisfies `BinaryOperation` contract; no compile warning

### TC-04: `std::accumulate` does not modify the input range
- **Given:** Constexpr array
- **When:** `std::accumulate` processes it
- **Then:** Array unchanged; `constexpr` enforces immutability

### TC-05: Program runs without exceptions
- **Given:** No throwing operations
- **When:** Executed
- **Then:** No `std::exception` or signal raised

### TC-06: Output ends with `\n` not `\r\n`
- **Given:** `<< "\n"` used
- **When:** Output on Linux
- **Then:** Single `\n` char; no Windows-style line ending

## Edge Cases
- Cost value `INT_MIN`: accumulation with other positives may overflow
- `std::numeric_limits<int>::max()` as cost: overflow
- Array of `Step` objects with fractional (float) costs: type mismatch
- Swapped step order: result unchanged

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Perfect Forwarding Idiom | Scenario 3 | total=5\n"`
- `main` returns `0`
