# Test Plan: example-2

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 2 of the Rule of Zero idiom context with the same `Step`-accumulation pipeline, labelled `"Scenario 2"`. The compiler-generated copy constructor for `Step` performs a bit-for-bit copy of the single `int cost` member — demonstrated by `Step s1{2}; Step s2 = s1;` producing `s2.cost == 2` — confirming that compiler defaults are correct with no user intervention required.

### What to Test & How
- Assert `total == 5` for costs `{1, 1, 2, 1}` with initial value `0` (in-process value check).
- Capture stdout and assert the exact string `"Rule Of Zero Idiom | Scenario 2 | total=5"` (stdout capture).
- Verify the compiler-generated copy constructor for `Step` works correctly: `Step s2 = Step{2}; assert(s2.cost == 2)`.
- Confirm the lambda closure state is empty: `[]` capture ensures a pure function.
- Verify `std::accumulate`'s internal accumulator is a local `int` variable, auto-destructed on return with no manual cleanup.

### How the Test Cases Were Developed
TC-01 is the canonical correctness case. TC-02 validates the Scenario 2 label. TC-03 directly exercises the compiler-generated copy constructor for `Step` — the central Rule-of-Zero demonstration. TC-04 confirms empty lambda closure state. TC-05 checks that `std::accumulate`'s internal accumulator is managed automatically. TC-06 establishes cross-scenario consistency between Scenarios 1 and 2.

## Overview
Demonstrates Scenario 2 of the Rule of Zero idiom using the Step-accumulation pipeline with a Scenario-2-labeled stdout output.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** Rule of Zero Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Accumulated total is 5
- **Given:** `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** Accumulated from `0`
- **Then:** `total == 5`

### TC-02: Scenario 2 label correct
- **Given:** Normal completion
- **When:** Output printed
- **Then:** stdout is `"Rule Of Zero Idiom | Scenario 2 | total=5\n"`

### TC-03: Compiler-generated copy for `Step` works correctly
- **Given:** `Step s1{2}; Step s2 = s1;`
- **When:** `s2.cost` read
- **Then:** Returns `2`; bit-for-bit copy of `int cost`

### TC-04: Lambda closure state is empty
- **Given:** `[]` capture
- **When:** Lambda constructed
- **Then:** No closure variables allocated; pure function

### TC-05: `std::accumulate` does not require destructors to be called during operation
- **Given:** Accumulate with temporary accumulator `sum`
- **When:** Lambda return value replaces accumulator
- **Then:** Old accumulator discarded by assignment; no destructor semantics beyond `int`

### TC-06: Scenarios 1 and 2 have identical logic
- **Given:** Both example-1.cpp and example-2.cpp
- **When:** Compared
- **Then:** Code identical except for `"Scenario 2"` label

## Edge Cases
- Negative sum: valid; `int` supports negative values
- Very large positive sum: overflow risk
- Steps with equal cost: all contribute equally
- Single-element array: total equals that element's cost

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Rule Of Zero Idiom | Scenario 2 | total=5\n"`
- `main` returns `0`
