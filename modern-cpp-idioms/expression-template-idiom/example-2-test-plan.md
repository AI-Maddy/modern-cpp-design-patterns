# Test Plan: example-2

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 2 of the Expression Template idiom context with the same `Step`-accumulation pipeline as Scenario 1, tagged with a `"Scenario 2"` stdout label. The `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}` is reduced by a stateless lambda via `std::accumulate`, and all positive costs ensure the running sum is monotonically increasing throughout the fold.

### What to Test & How
- Assert `total == 5` for costs `{1, 1, 2, 1}` with initial value `0` (in-process value check).
- Capture stdout and assert the exact string `"Expression Template Idiom | Scenario 2 | total=5"` (stdout capture).
- Verify the lambda satisfies the `BinaryOperation` contract: accepts `(int, const Step&)` and returns `int` (type-level verification).
- Confirm all cost values are positive, making the partial sums monotonically increasing: `1, 2, 4, 5` after each step.
- Verify the `constexpr` array is not modified by `std::accumulate` since the lambda reads `s.cost` via const reference.

### How the Test Cases Were Developed
TC-01 is the canonical correctness case. TC-02 verifies the Scenario 2 label. TC-03 tests that the lambda's type signature is compatible with `std::accumulate`'s `BinaryOperation` parameter. TC-04 traces monotonic partial sums to verify left-to-right traversal order. TC-05 confirms the `constexpr` array remains unchanged, and TC-06 confirms that Scenario 2 produces the same total as Scenario 1, establishing cross-scenario consistency.

## Overview
Demonstrates Scenario 2 of the Expression Template idiom using the standard Step-cost accumulation pattern and printing a Scenario-2-labeled total.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** Expression Template Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Total is 5 for costs {1,1,2,1}
- **Given:** Standard four-element cost array
- **When:** Accumulated from initial `0`
- **Then:** `total == 5`

### TC-02: Scenario 2 label is correct
- **Given:** Program completes
- **When:** Output line printed
- **Then:** stdout contains `"Expression Template Idiom | Scenario 2 | total=5\n"`

### TC-03: Lambda is a binary operation suitable for std::accumulate
- **Given:** Lambda `[](int sum, const Step& s) { return sum + s.cost; }`
- **When:** Type-checked against `BinaryOperation` concept
- **Then:** Takes `(int, const Step&)` and returns `int`; valid for `std::accumulate`

### TC-04: Partial results are monotonically increasing (all costs > 0)
- **Given:** All costs `{1,1,2,1}` are positive
- **When:** Accumulation proceeds
- **Then:** Running sum never decreases; final total exceeds all partial sums

### TC-05: `flow` is not modified during accumulation
- **Given:** Constexpr array
- **When:** Read-only lambda processes it
- **Then:** Array contents unchanged after `std::accumulate` returns

### TC-06: Output is terminated with a newline
- **Given:** `std::cout << "..." << "\n"`
- **When:** Output flushed
- **Then:** Line ends with `\n`; output tool shows one complete line

## Edge Cases
- `Step{cost = 0}`: total unchanged by that element
- `Step{cost = -1}`: total decremented by 1
- Changing initial value to `100`: total becomes `105`
- Array of size `1`: total equals the single step's cost

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Expression Template Idiom | Scenario 2 | total=5\n"`
- `main` returns `0`
