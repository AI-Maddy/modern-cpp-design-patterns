# Test Plan: example-4

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 4 of the Perfect Forwarding idiom context with the standard `Step`-accumulation pipeline. The `constexpr std::array<Step, 4>` data is placed in the read-only segment at compile time (`constexpr` zero-runtime-cost guarantee), the lambda is stateless and eligible for inlining by the compiler at `-O2`, and `sizeof(Step) == sizeof(int)` because the aggregate has exactly one field with no vtable. These properties are relevant to Perfect Forwarding's goal of zero-overhead argument passing.

### What to Test & How
- Assert `total == 5` for costs `{1, 1, 2, 1}` with initial value `0` (in-process value check).
- Capture stdout and assert the exact string `"Perfect Forwarding Idiom | Scenario 4 | total=5"` (stdout capture).
- Verify the lambda is eligible for inlining: it is stateless and has a trivial body (compiler inlining property).
- Confirm `constexpr` array data lives in `.rodata`: no runtime initialisation, no `new`/`malloc`.
- Verify `sizeof(Step) == sizeof(int)` to confirm layout compatibility with `int` and no vtable overhead.

### How the Test Cases Were Developed
TC-01 is the canonical correctness case. TC-02 validates the Scenario 4 label. TC-03 tests compiler inlining eligibility of the lambda. TC-04 and TC-05 confirm `constexpr` segment placement and `Step` layout compatibility. TC-06 verifies the only code difference from example-3 is the scenario label substring.

## Overview
Demonstrates Scenario 4 of the Perfect Forwarding idiom with the Step-accumulation pattern and a Scenario-4-labeled output line.

## Unit Under Test
- **File:** `example-4.cpp`
- **Pattern:** Perfect Forwarding Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Sum of four steps is 5
- **Given:** Costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` with initial `0`
- **Then:** `total == 5`

### TC-02: Scenario 4 label in stdout
- **Given:** Normal execution
- **When:** `std::cout` reached
- **Then:** stdout is `"Perfect Forwarding Idiom | Scenario 4 | total=5\n"`

### TC-03: Lambda is eligible for inlining by the compiler
- **Given:** Stateless lambda with simple body
- **When:** Compiled with `-O2`
- **Then:** Compiler likely inlines the lambda; no function call overhead

### TC-04: `constexpr` array data is zero overhead at runtime
- **Given:** `constexpr std::array<Step, 4> flow`
- **When:** Accessed via iterators
- **Then:** Compiler places data in `.rodata`; runtime does not initialise it

### TC-05: `Step` with a single `int` field is layout-compatible with `int`
- **Given:** `struct Step { int cost; }` with no virtual members
- **When:** `sizeof(Step)` evaluated
- **Then:** `sizeof(Step) == sizeof(int)`

### TC-06: Scenario numbering in label is the only code difference vs other scenarios
- **Given:** example-4.cpp vs example-3.cpp
- **When:** Diff applied
- **Then:** Only the `"Scenario 4"` vs `"Scenario 3"` substring differs

## Edge Cases
- Adding a 5th element `Step{10}`: total becomes `15`
- Removing an element from the middle: total reduced by that element's cost
- Negative initial accumulator: final total is `initial + 5`
- Type-safe accumulation vs reinterpret cast: accesses via field name guarantee safety

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Perfect Forwarding Idiom | Scenario 4 | total=5\n"`
- `main` returns `0`
