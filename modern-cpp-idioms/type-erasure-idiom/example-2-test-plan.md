# Test Plan: example-2

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 2 of the Type Erasure idiom context with the same `Step`-accumulation pipeline as Scenario 1, labelled `"Scenario 2"`. The lambda accepts `const Step&` without needing to know anything else about the `Step` type beyond the `cost` field — a form of structural type erasure: the lambda works for any type with an accessible `cost` member, without type identity mattering. The output is printed via three chained `<<` operators.

### What to Test & How
- Assert `total == 5` for costs `{1, 1, 2, 1}` with initial value `0` (in-process value check).
- Capture stdout and assert the exact string `"Type Erasure Idiom | Scenario 2 | total=5"` (stdout capture).
- Verify the lambda does not hold type-specific references beyond `Step::cost` (structural type-erasure check).
- Confirm `Step::cost` is `int`, so `int + int = int` without implicit conversion in the lambda.
- Verify the three chained `<<` operators produce output in the correct concatenated order.

### How the Test Cases Were Developed
TC-01 is the canonical correctness case. TC-02 validates the Scenario 2 label. TC-03 tests the structural type-erasure property of the lambda. TC-04 confirms `int` type consistency in the `cost` field. TC-05 probes the `constexpr` zero-runtime-cost data embedding. TC-06 verifies the `<<` operator chaining order.

## Overview
Demonstrates Scenario 2 of the Type Erasure idiom using the Step-cost accumulation pipeline and a Scenario-2-labeled stdout output.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** Type Erasure Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Total is 5 for costs {1,1,2,1}
- **Given:** Standard constexpr array
- **When:** Accumulated from `0`
- **Then:** `total == 5`

### TC-02: Scenario 2 label in output
- **Given:** Normal completion
- **When:** Output line printed
- **Then:** stdout is `"Type Erasure Idiom | Scenario 2 | total=5\n"`

### TC-03: Lambda does not hold type-specific references
- **Given:** Generic-enough lambda via const reference to `Step`
- **When:** Applied to `Step` objects
- **Then:** Works for any type with an accessible `cost` member; no type erasure needed at this level

### TC-04: `Step::cost` is an `int` — well-suited for accumulation
- **Given:** `struct Step { int cost; }`
- **When:** `cost` accessed
- **Then:** No implicit conversion; `int + int = int`

### TC-05: `constexpr` keyword prevents runtime initialisation overhead
- **Given:** `constexpr std::array<Step, 4> flow`
- **When:** Compiled
- **Then:** Array computed at compile time; zero runtime allocation

### TC-06: Output uses `<<` operator chaining correctly
- **Given:** `std::cout << "..." << total << "\n"`
- **When:** Executed
- **Then:** All three parts concatenated to stdout in order

## Edge Cases
- `total == 0`: possible if all costs are `0`
- `total < 0`: possible with negative costs
- Runtime assertion: `assert(total == 5)` would pass
- Changing `int` to `unsigned`: negative costs would wrap to large positive values

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Type Erasure Idiom | Scenario 2 | total=5\n"`
- `main` returns `0`
