# Test Plan: example-5

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 5 of the Rule of Zero idiom context — the final scenario — accumulating `Step::cost` values and printing the total with a `"Scenario 5"` label. The `Step` struct has all six special members implicitly provided by the compiler — default constructor, copy constructor, copy assignment, move constructor, move assignment, and destructor — because it declares only one `int cost` member with no resources to manage, fully exemplifying the Rule of Zero.

### What to Test & How
- Assert `total == 5` for `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial value `0` (in-process value check).
- Capture stdout and assert the exact string `"Rule Of Zero Idiom | Scenario 5 | total=5"` (stdout capture).
- Verify all six compiler-implicitly-provided special members for `Step` are present and trivial (type trait checks).
- Confirm the `constexpr` array is a zero-cost abstraction: data lives in `.rodata` with no runtime constructor.
- Verify cross-scenario consistency: all five Rule-of-Zero Idiom examples produce `total=5` (family-wide regression check).

### How the Test Cases Were Developed
TC-01 is the canonical correctness case. TC-02 validates the Scenario 5 label. TC-03 verifies all six implicitly-provided special members for `Step`, which is the comprehensive Rule-of-Zero compliance check. TC-04 confirms `constexpr` zero-runtime-cost data embedding. TC-05 confirms locale-independence of integer output. TC-06 establishes family-wide cross-scenario regression coverage.

## Overview
Demonstrates Scenario 5 of the Rule of Zero idiom with the Step-cost pipeline, printing a Scenario-5-labeled total to stdout.

## Unit Under Test
- **File:** `example-5.cpp`
- **Pattern:** Rule of Zero Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Accumulated costs equal 5
- **Given:** `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` from initial `0`
- **Then:** `total == 5`

### TC-02: Scenario 5 label in stdout
- **Given:** Program completes normally
- **When:** Output written
- **Then:** stdout is `"Rule Of Zero Idiom | Scenario 5 | total=5\n"`

### TC-03: All five special members are implicitly provided for `Step`
- **Given:** `struct Step { int cost; }` with no user-declared special members
- **When:** Compiler analyses the class
- **Then:** Default constructor, copy constructor, copy assignment, move constructor, move assignment, and destructor are all implicitly declared

### TC-04: `constexpr` array is a zero-cost abstraction
- **Given:** `constexpr std::array<Step, 4> flow`
- **When:** Binary inspected
- **Then:** Data in `.rodata`; no constructor called at runtime

### TC-05: Output does not depend on locale or environment variables
- **Given:** Only integer arithmetic and string literals
- **When:** Program runs in any locale
- **Then:** Output is `"Rule Of Zero Idiom | Scenario 5 | total=5\n"` regardless

### TC-06: All five Rule-of-Zero examples produce identical results
- **Given:** example-1 through example-5 under Rule of Zero Idiom
- **When:** All compiled and executed
- **Then:** All print `total=5`; scenario number in label is the only distinguishing text

## Edge Cases
- Cost `0` for all: total `0`
- Cost `1` for all: total `4`
- Cost `5` for one, rest `0`: total `5`
- Changing `int cost` to `unsigned int` (hypothetical): negative costs wrap around to large positive values

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Rule Of Zero Idiom | Scenario 5 | total=5\n"`
- `main` returns `0`
