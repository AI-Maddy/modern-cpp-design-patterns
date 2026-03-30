# Test Plan: example-5

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 5 of the RAII idiom context — the final entry in the five-scenario family — accumulating four `Step::cost` values from a `constexpr` array and printing the result with a `"Scenario 5"` label. The lambda behaves identically to `std::plus<int>` applied to extracted `cost` values, confirming that simple field-extraction lambdas are functionally equivalent to standard projector-plus combinations. The `Step` struct satisfies the LiteralType requirement, enabling its use in `constexpr` contexts.

### What to Test & How
- Assert `total == 5` for `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial value `0` (in-process value check).
- Capture stdout and assert the exact string `"Resource Acquisition Is Initialization Idiom | Scenario 5 | total=5"` (stdout capture).
- Verify the lambda is functionally equivalent to `std::plus<int>` applied to extracted `Step::cost` values (semantic equivalence check).
- Confirm `std::accumulate` returns the value directly into `const int total` without an intermediate variable.
- Verify cross-scenario consistency: all five RAII Idiom examples produce `total=5` (family-wide regression check).

### How the Test Cases Were Developed
TC-01 is the canonical correctness case. TC-02 validates the Scenario 5 label. TC-03 tests the semantic equivalence of the lambda to `std::plus<int>` with a projector. TC-04 confirms direct assignment from `std::accumulate` to `const int total`. TC-05 checks `Step` satisfies LiteralType for `constexpr` contexts. TC-06 establishes family-wide cross-scenario regression coverage.

## Overview
Demonstrates Scenario 5 of the RAII idiom with the Step-cost accumulation pattern and a Scenario-5-labeled stdout output.

## Unit Under Test
- **File:** `example-5.cpp`
- **Pattern:** Resource Acquisition Is Initialization (RAII) Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Accumulated total is 5 for {1,1,2,1}
- **Given:** Standard constexpr array
- **When:** `std::accumulate` run
- **Then:** `total == 5`

### TC-02: Scenario 5 label in output
- **Given:** Normal execution
- **When:** `std::cout` executes
- **Then:** stdout is `"Resource Acquisition Is Initialization Idiom | Scenario 5 | total=5\n"`

### TC-03: Lambda binary op is functionally equivalent to `std::plus<int>` with Step extraction
- **Given:** Lambda `[](int sum, const Step& s) { return sum + s.cost; }`
- **When:** Applied to `Step` objects
- **Then:** Behaves identically to `std::plus<int>` applied to extracted `cost` values

### TC-04: `std::accumulate` returns the computed value directly
- **Given:** `const int total = std::accumulate(...)`
- **When:** Assignment executed
- **Then:** `total` receives the correct value `5` directly; no intermediate variable needed

### TC-05: `Step` struct can be used in a `constexpr` context
- **Given:** `constexpr std::array<Step, 4> flow`
- **When:** Compiled
- **Then:** No `constexpr` violation; `Step` satisfies LiteralType requirements

### TC-06: All five RAII Idiom examples produce consistent results
- **Given:** All five example files
- **When:** Run
- **Then:** Each prints `total=5`; only scenario label number changes

## Edge Cases
- `Step{INT_MAX}` alone: valid, total is `INT_MAX`
- `Step{-5}` and `Step{10}`: total is net `5`
- Very deep accumulation (long array): no stack overflow; `std::accumulate` is iterative
- `total` used in an assertion: `assert(total == 5)` would pass

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Resource Acquisition Is Initialization Idiom | Scenario 5 | total=5\n"`
- `main` returns `0`
