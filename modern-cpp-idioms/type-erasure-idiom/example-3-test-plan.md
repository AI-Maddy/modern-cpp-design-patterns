# Test Plan: example-3

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 3 of the Type Erasure idiom context by accumulating four `Step::cost` values and printing the result with a `"Scenario 3"` label. The lambda binary operation `[](int, const Step&) -> int` has a well-matched type signature for `std::accumulate`'s `BinaryOperation` parameter, and `constexpr std::array` member functions `begin()` and `end()` are themselves `constexpr` in C++17, enabling compile-time iterator evaluation.

### What to Test & How
- Assert `total == 5` for `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial value `0` (in-process value check).
- Capture stdout and assert the exact string `"Type Erasure Idiom | Scenario 3 | total=5"` (stdout capture).
- Verify the lambda's type signature `(int, const Step&) -> int` is well-matched to `std::accumulate`'s `BinaryOperation` (type-level check).
- Confirm `flow.begin()` and `flow.end()` are `constexpr` in C++17, enabling compile-time iterator availability.
- Verify the output format uses the same `"<IdiomName> | Scenario N | total=V"` structure as other idioms.

### How the Test Cases Were Developed
TC-01 is the canonical correctness case. TC-02 validates the Scenario 3 label. TC-03 tests the lambda's `BinaryOperation` type compatibility. TC-04 confirms C++17 `constexpr` iterator support. TC-05 verifies the absence of exception paths. TC-06 tests the output label format consistency across idioms.

## Overview
Demonstrates Scenario 3 of the Type Erasure idiom using the Step-accumulation pipeline and a Scenario-3-labeled output line.

## Unit Under Test
- **File:** `example-3.cpp`
- **Pattern:** Type Erasure Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Standard accumulation gives total=5
- **Given:** `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** Accumulated from `0`
- **Then:** `total == 5`

### TC-02: Scenario 3 label correct in output
- **Given:** Normal execution
- **When:** cout runs
- **Then:** stdout is `"Type Erasure Idiom | Scenario 3 | total=5\n"`

### TC-03: Lambda binary op types are well-matched
- **Given:** `[](int sum, const Step& s) -> int`
- **When:** Passed to `std::accumulate<Iter, int, BinaryOp>`
- **Then:** Return type `int` matches accumulator type; clean instantiation

### TC-04: `constexpr std::array` supports `begin()` and `end()` as constexpr
- **Given:** C++17 `constexpr` std::array member functions
- **When:** Iterators taken
- **Then:** `flow.begin()` and `flow.end()` are valid at compile time

### TC-05: No exception handling needed
- **Given:** `std::accumulate` with integer ops and no allocations
- **When:** Executed
- **Then:** No exceptions possible; `noexcept` would be valid here

### TC-06: Output label is longer than other idioms but otherwise structured the same
- **Given:** `"Type Erasure Idiom | Scenario 3 | total=5\n"`
- **When:** Compared to label pattern of other idioms
- **Then:** Format `"<IdiomName> | Scenario N | total=V\n"` is consistent

## Edge Cases
- Replace `Step{1}` with `Step{0}` for all: total `0`
- Replace `Step{2}` with `Step{20}`: total `23`
- Remove one element: total changes by the removed element's cost
- Duplicate array: two calls to `std::accumulate` give same result

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Type Erasure Idiom | Scenario 3 | total=5\n"`
- `main` returns `0`
