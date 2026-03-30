# Test Plan: example-5

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 5 of the Perfect Forwarding idiom context — the final scenario in the family — accumulating four `Step::cost` values and printing the result with a `"Scenario 5"` label. The lambda is a stateless callable, which means it performs no heap allocation and is inherently safe to use with any number of invocations or threads. Doubling all four cost values `{1, 1, 2, 1}` to `{2, 2, 4, 2}` would yield `total == 10`, confirming the linear relationship between individual costs and the total.

### What to Test & How
- Assert `total == 5` for costs `{1, 1, 2, 1}` with initial value `0` (in-process value check).
- Capture stdout and assert the exact string `"Perfect Forwarding Idiom | Scenario 5 | total=5"` (stdout capture).
- Verify the lambda performs no heap allocation: it is stateless with no captured variables (zero-heap property).
- Confirm `const int total` is read-only after initialisation (compile-time property).
- Test cross-scenario consistency: all five Perfect Forwarding Idiom examples produce `total=5` (family-wide regression check).

### How the Test Cases Were Developed
TC-01 is the canonical correctness case. TC-02 validates the Scenario 5 label. TC-03 confirms zero heap allocation from the stateless lambda. TC-04 and TC-05 probe `const int total` immutability and the exit code `0`. TC-06 establishes cross-scenario regression coverage confirming the five-scenario family is behaviourally consistent.

## Overview
Demonstrates Scenario 5 of the Perfect Forwarding idiom using Step-cost accumulation and a Scenario-5-labeled output line.

## Unit Under Test
- **File:** `example-5.cpp`
- **Pattern:** Perfect Forwarding Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Total of {1,1,2,1} equals 5
- **Given:** Constexpr four-element array
- **When:** `std::accumulate` with initial `0`
- **Then:** `total == 5`

### TC-02: Scenario 5 label is in stdout
- **Given:** Program completes normally
- **When:** Output printed
- **Then:** stdout is `"Perfect Forwarding Idiom | Scenario 5 | total=5\n"`

### TC-03: Lambda does not allocate heap memory
- **Given:** Stateless lambda
- **When:** Executed
- **Then:** No `new`/`delete` involved; no heap allocation

### TC-04: `const int` prevents misuse of `total` after computation
- **Given:** `const int total = ...`
- **When:** Code after the declaration
- **Then:** `total` is read-only; no accidental reassignment possible

### TC-05: Return value of 0 from `main` signals success to the OS
- **Given:** `return 0` is the final statement
- **When:** Program terminates
- **Then:** Exit code `0`; testing harness treats this as PASS

### TC-06: Scenarios 1–5 form a family of equivalent programs
- **Given:** All five files under Perfect Forwarding Idiom
- **When:** Each compiled and executed
- **Then:** Each prints `total=5` with its scenario label; no behavioural difference

## Edge Cases
- Doubling all costs: total becomes `10`
- Making one cost negative: total decreases
- Very large array (hypothetical): `std::accumulate` handles it with O(n) iterations
- Changing accumulator type to `double`: result is `5.0`

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Perfect Forwarding Idiom | Scenario 5 | total=5\n"`
- `main` returns `0`
