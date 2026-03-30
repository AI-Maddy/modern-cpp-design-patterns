# Test Plan: example-3

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 3 of the CRTP idiom context by reducing a `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}` using `std::accumulate` and a stateless empty-capture lambda. The result is stored in `const int total` and printed with a `"Scenario 3"` label, illustrating a deterministic, compile-time-constant data-reduction pipeline with no runtime side effects.

### What to Test & How
- Assert `total == 5` for the canonical four-step array with initial accumulator `0` (in-process value check).
- Capture stdout and assert the exact string `"Curiously Recurring Template Pattern Idiom | Scenario 3 | total=5"` (stdout capture).
- Verify the `constexpr` array provides compile-time data: no runtime initialisation should occur, confirmed by inspecting the assembly or reasoning from the `constexpr` qualifier.
- Confirm the lambda has an empty capture list `[]`, making it stateless between invocations (code-inspection property).
- Test that removing a single element (e.g., reducing to three steps `{1, 2, 1}`) changes `total` to `4`, validating per-element sensitivity.

### How the Test Cases Were Developed
TC-01 is the primary correctness case derived from the fixed `constexpr` data. TC-02 validates the `"Scenario 3"` label. TC-03 exploits the `constexpr` qualifier to reason about compile-time data availability, ensuring no runtime initialisation cost. TC-04 focuses on the statelessness property of the lambda by confirming the empty capture list. TC-05 tests determinism across repeated runs, and TC-06 introduces a synthetic three-element substitution to verify that element count directly affects the total.

## Overview
Demonstrates Scenario 3 of the CRTP idiom by summing four `Step::cost` values via `std::accumulate` and emitting a labeled total to stdout.

## Unit Under Test
- **File:** `example-3.cpp`
- **Pattern:** Curiously Recurring Template Pattern (CRTP) Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Sum of {1,1,2,1} is 5
- **Given:** Standard four-element cost array
- **When:** Accumulated from `0`
- **Then:** `total == 5`

### TC-02: Correct Scenario 3 label in output
- **Given:** Program runs
- **When:** `std::cout` executes
- **Then:** stdout contains `"Curiously Recurring Template Pattern Idiom | Scenario 3 | total=5\n"`

### TC-03: Constexpr array guarantees compile-time data
- **Given:** `constexpr std::array<Step, 4> flow{...}`
- **When:** Compiled
- **Then:** Array data is embedded at compile time; no runtime initialisation cost

### TC-04: Lambda is not storing state between invocations
- **Given:** Stateless lambda `[](...){ ... }`
- **When:** Called four times
- **Then:** Each call depends only on its arguments, not on any captured or static state

### TC-05: `std::accumulate` does not reverse the range
- **Given:** Four steps in order `{1, 1, 2, 1}`
- **When:** Accumulated left to right
- **Then:** Result is same as right-to-left only because addition is commutative; order does not matter for correctness here

### TC-06: Removing one element changes the total predictably
- **Given:** Array of three steps `{1, 2, 1}` (hypothetical)
- **When:** Accumulated
- **Then:** `total == 4`

## Edge Cases
- All zero costs: `total == 0`
- Single large cost, e.g., `Step{1000}`: total equals that cost plus others
- `Step` with uninitialised `cost` (hypothetical): undefined behaviour; avoid non-initialised aggregates
- Non-contiguous memory (hypothetical vector): `std::accumulate` works identically

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Curiously Recurring Template Pattern Idiom | Scenario 3 | total=5\n"`
- `main` returns `0`
