# Test Plan: example-3

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 3 of the NVI idiom context by accumulating four `Step::cost` values from a `constexpr` array and printing the result with a `"Scenario 3"` label. The `constexpr` qualifier allows the compiler to fold the entire accumulation to the compile-time constant `5` at optimisation level `-O2` or higher, demonstrating zero runtime overhead — a trait consistent with the NVI principle of separating implementation from interface without sacrificing performance.

### What to Test & How
- Assert `total == 5` for `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial value `0` (in-process value check).
- Capture stdout and assert the exact string `"Non Virtual Interface Idiom | Scenario 3 | total=5"` (stdout capture).
- Verify `Step::cost` is accessed via `const Step&` in the lambda: no copy of `Step` is made during accumulation.
- Confirm the program produces no stderr output: all output goes exclusively to stdout.
- Test that removing `Step{2}` from the array reduces the three-element total to `3` (element-removal boundary test).

### How the Test Cases Were Developed
TC-01 is the canonical correctness case. TC-02 validates the Scenario 3 label. TC-03 confirms compile-time constant folding under optimisation, establishing a performance property. TC-04 tests `const Step&` access to confirm no unnecessary copies. TC-05 and TC-06 check stderr absence and element-removal sensitivity respectively.

## Overview
Demonstrates Scenario 3 of the NVI idiom through the Step-accumulation pattern, producing a labeled total on stdout.

## Unit Under Test
- **File:** `example-3.cpp`
- **Pattern:** Non-Virtual Interface (NVI) Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Sum of {1,1,2,1} is 5
- **Given:** Standard four-step constexpr array
- **When:** `std::accumulate` applied
- **Then:** `total == 5`

### TC-02: Scenario 3 label correct
- **Given:** Normal program exit
- **When:** Output written
- **Then:** stdout is `"Non Virtual Interface Idiom | Scenario 3 | total=5\n"`

### TC-03: Constexpr ensures compile-time data availability
- **Given:** `constexpr std::array<Step, 4> flow`
- **When:** Optimised build
- **Then:** Compiler may fold the entire accumulation to constant `5`

### TC-04: `Step::cost` member read via const reference
- **Given:** Lambda parameter `const Step& s`
- **When:** `s.cost` accessed
- **Then:** No copy of `Step`; direct member access through reference

### TC-05: Program produces no stderr output
- **Given:** No error-handling paths
- **When:** Executed
- **Then:** stderr is empty; all output goes to stdout

### TC-06: Removing one step reduces total by its cost
- **Given:** Removing `Step{2}` from the array
- **When:** Three-element accumulation
- **Then:** `total == 3`

## Edge Cases
- Steps with the same cost: total = n × cost
- Initial value `INT_MAX`: immediate overflow before first step
- Passing `flow.end(), flow.begin()` (reversed): undefined behaviour
- Empty capture list prevents accidental reference capture

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Non Virtual Interface Idiom | Scenario 3 | total=5\n"`
- `main` returns `0`
