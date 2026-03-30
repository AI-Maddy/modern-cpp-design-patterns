# Test Plan: example-4

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 4 of the NVI idiom context with the standard `Step`-accumulation pipeline. The `Step` struct is a plain data aggregate with no base class, no virtual methods, and `sizeof(Step) == sizeof(int)` because no vtable is present — a deliberate contrast with the NVI base class that does carry virtual methods. The lambda's return type `int` exactly matches the accumulator type, ensuring no implicit conversion in the `std::accumulate` template instantiation.

### What to Test & How
- Assert `total == 5` for costs `{1, 1, 2, 1}` with initial value `0` (in-process value check).
- Capture stdout and assert the exact string `"Non Virtual Interface Idiom | Scenario 4 | total=5"` (stdout capture).
- Verify `sizeof(Step) == sizeof(int)` to confirm no vtable or padding is present in the aggregate (size trait check).
- Confirm the lambda's return type matches the accumulator type `int` exactly: no narrowing or widening conversions occur.
- Test that adding a zero-cost `Step{0}` to the array leaves the total unchanged at `5`.

### How the Test Cases Were Developed
TC-01 is the canonical correctness case. TC-02 validates the Scenario 4 label. TC-03 tests `Step`'s size to confirm the absence of a vtable, which is a key structural difference between `Step` and an NVI base class. TC-04 and TC-05 check type-matching properties relevant to template instantiation. TC-06 introduces a zero-cost addition as a boundary case for the additive identity.

## Overview
Demonstrates Scenario 4 of the NVI idiom with the standard Step-cost pipeline and a Scenario-4-labeled stdout line.

## Unit Under Test
- **File:** `example-4.cpp`
- **Pattern:** Non-Virtual Interface (NVI) Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Total for {1,1,2,1} is 5
- **Given:** Constexpr four-element array
- **When:** Accumulated from `0`
- **Then:** `total == 5`

### TC-02: Scenario 4 label printed correctly
- **Given:** Program runs
- **When:** cout executes
- **Then:** stdout is `"Non Virtual Interface Idiom | Scenario 4 | total=5\n"`

### TC-03: `Step` struct has no base class or virtual methods
- **Given:** `struct Step { int cost; }`
- **When:** Analysed
- **Then:** Plain data structure; `sizeof(Step) == sizeof(int)`; no vtable

### TC-04: Lambda binary op returns the same type as initial value
- **Given:** Initial value `0` (type `int`), lambda returns `sum + s.cost` (type `int`)
- **When:** Template instantiation
- **Then:** Return type matches accumulator type; no implicit conversion

### TC-05: Constexpr array prevents mutation at compile time
- **Given:** `constexpr std::array<Step, 4> flow`
- **When:** Any mutation attempted on `flow`
- **Then:** Compile error

### TC-06: Adding a zero-cost step leaves total unchanged
- **Given:** Array `{Step{1}, Step{1}, Step{2}, Step{1}, Step{0}}`
- **When:** Accumulated
- **Then:** `total == 5`

## Edge Cases
- Negative cost: total decremented
- Overflow: UB for `int` accumulator
- Empty array: returns `0`
- Accumulator of `unsigned int`: wraps on underflow

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Non Virtual Interface Idiom | Scenario 4 | total=5\n"`
- `main` returns `0`
