# Test Plan: example-1

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 1 of the RAII idiom context by accumulating `Step::cost` values from a `constexpr std::array<Step, 4>` using `std::accumulate` and a stateless lambda. The `Step` objects are acquired (created) at compile time via `constexpr` brace-initialisation and released (destructed) automatically at end of scope — a zero-overhead RAII lifecycle — and the accumulated `const int total` is printed with a `"Scenario 1"` label.

### What to Test & How
- Assert `total == 5` for `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial value `0` (in-process value check).
- Capture stdout and assert the exact string `"Resource Acquisition Is Initialization Idiom | Scenario 1 | total=5"` (stdout capture).
- Verify the lambda is a pure binary function with no side effects (purity check).
- Confirm all four array elements are visited once by `std::accumulate` (range coverage check).
- Test that `const int total` cannot be modified after initialisation (compile-time immutability property).

### How the Test Cases Were Developed
TC-01 is the canonical correctness case from the fixed data. TC-02 validates the exact Scenario 1 label. TC-03 tests lambda purity as a precondition for correct accumulation. TC-04 confirms full element coverage. TC-05 probes `const int total` immutability. TC-06 verifies exit code `0` as a basic pass/fail signal for the test harness.

## Overview
Demonstrates Scenario 1 of the RAII idiom by accumulating `Step::cost` fields via `std::accumulate` and printing the labeled total.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Resource Acquisition Is Initialization (RAII) Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Sum of {1,1,2,1} is 5
- **Given:** `constexpr std::array<Step,4>`
- **When:** `std::accumulate` with initial `0`
- **Then:** `total == 5`

### TC-02: Scenario 1 label printed
- **Given:** Normal execution
- **When:** `std::cout` runs
- **Then:** stdout is `"Resource Acquisition Is Initialization Idiom | Scenario 1 | total=5\n"`

### TC-03: Lambda is a pure binary function
- **Given:** `[](int sum, const Step& s) { return sum + s.cost; }`
- **When:** Called
- **Then:** No side effects; pure functional semantics

### TC-04: All four elements contribute
- **Given:** Four-element range
- **When:** `std::accumulate` applied
- **Then:** Lambda called four times

### TC-05: `const int total` ensures result is not modified
- **Given:** `const int total = ...`
- **When:** Code executes
- **Then:** `total` holds `5` throughout; no reassignment

### TC-06: Program exit code is 0
- **Given:** No error paths
- **When:** `return 0` reached
- **Then:** OS receives exit code `0`

## Edge Cases
- Zero cost step: total unaffected
- Negative cost step: total decremented
- All costs zero: total is `0`
- Initial value `1000`: total is `1005`

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Resource Acquisition Is Initialization Idiom | Scenario 1 | total=5\n"`
- `main` returns `0`
