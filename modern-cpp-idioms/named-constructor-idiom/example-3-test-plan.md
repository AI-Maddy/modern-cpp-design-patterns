# Test Plan: example-3

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 3 of the Named Constructor idiom context by reducing a `constexpr std::array<Step, 4>` using `std::accumulate` with a stateless lambda and printing the result with a `"Scenario 3"` label. The lambda parameter type `const Step&` is type-compatible with the `std::accumulate` template instantiation over `std::array<Step,4>::iterator` and `int`, confirming that no implicit conversions are introduced.

### What to Test & How
- Assert `total == 5` for `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial value `0` (in-process value check).
- Capture stdout and assert the exact string `"Named Constructor Idiom | Scenario 3 | total=5"` (stdout capture).
- Verify the lambda parameter type is compatible with `const Step&` without implicit conversions (type-compatibility check).
- Confirm no dynamic memory is allocated: all objects are stack-resident `constexpr` or local variables (zero-heap check).
- Verify the `constexpr` array is read-only during accumulation: `flow` is not mutated by the `const Step&` lambda.

### How the Test Cases Were Developed
TC-01 is the canonical correctness case. TC-02 validates the Scenario 3 label. TC-03 focuses on the lambda's type compatibility with `std::accumulate`'s instantiation, which is a compile-time correctness concern. TC-04 confirms the absence of heap allocation, relevant to the zero-overhead philosophy. TC-05 and TC-06 verify `constexpr` read-only behaviour and normal program termination.

## Overview
Demonstrates Scenario 3 of the Named Constructor idiom through the Step cost accumulation pattern, emitting a labeled total to stdout.

## Unit Under Test
- **File:** `example-3.cpp`
- **Pattern:** Named Constructor Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Accumulation result is 5 for {1,1,2,1}
- **Given:** Standard cost array
- **When:** `std::accumulate` applied
- **Then:** `total == 5`

### TC-02: Scenario 3 label is emitted
- **Given:** Successful execution
- **When:** cout executed
- **Then:** stdout is `"Named Constructor Idiom | Scenario 3 | total=5\n"`

### TC-03: Lambda parameter type is compatible with `Step`
- **Given:** `const Step& s` parameter
- **When:** Lambda passed to `std::accumulate<std::array<Step,4>::iterator, int, ...>`
- **Then:** Compiles without implicit conversions or warnings

### TC-04: No dynamic memory is allocated
- **Given:** All objects on the stack
- **When:** Program runs
- **Then:** Valgrind/sanitisers report zero heap allocations

### TC-05: Flow array is read-only during accumulation
- **Given:** `constexpr std::array<Step, 4> flow`
- **When:** Passed by iterators to `std::accumulate`
- **Then:** `flow` is not mutated; lambda takes `const Step&`

### TC-06: Program exits cleanly
- **Given:** No exception or error paths exist
- **When:** `return 0` reached
- **Then:** Exit code `0`

## Edge Cases
- Single negative step: total is negative
- Alternating positive and negative costs: cancellation may yield small total
- step.cost reading from an uninitialised struct (hypothetical): undefined behaviour
- Accumulation from `end()` to `begin()` (reversed range): undefined behaviour; only forward iteration is valid

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Named Constructor Idiom | Scenario 3 | total=5\n"`
- `main` returns `0`
- No memory errors or leaks
