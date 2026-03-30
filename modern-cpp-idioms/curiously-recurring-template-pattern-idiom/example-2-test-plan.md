# Test Plan: example-2

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 2 of the CRTP idiom context through the same `Step`-cost accumulation pipeline as Scenario 1, distinguished only by its `"Scenario 2"` stdout label. A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}` is reduced left-to-right by a pure stateless lambda, and `const int total` is printed — confirming identical numerical behaviour across the family of scenarios.

### What to Test & How
- Assert `total == 5` for costs `{1, 1, 2, 1}` with initial accumulator `0` (in-process value check).
- Capture stdout and assert the exact line `"Curiously Recurring Template Pattern Idiom | Scenario 2 | total=5"` (stdout capture).
- Verify the lambda is a pure function: calling it with the same `sum` and `Step` arguments always returns the same value (purity check).
- Trace the four intermediate partial sums `1, 2, 4, 5` to confirm left-to-right accumulation order (step-by-step accumulation check).
- Confirm the `constexpr` array is not mutated by inspecting that `flow` elements are unchanged after `std::accumulate` returns.

### How the Test Cases Were Developed
TC-01 is the canonical correctness case shared across all five scenarios. TC-02 verifies the `"Scenario 2"` label to distinguish this file from its siblings. TC-03 tests lambda purity by re-running the function on the same inputs. TC-04 traces sequential partial sums, which directly verifies the left-to-right traversal contract of `std::accumulate`. TC-05 and TC-06 check that the `constexpr` array is read-only and that both Scenario 1 and Scenario 2 produce identical totals.

## Overview
Demonstrates Scenario 2 of the CRTP idiom by accumulating `Step::cost` values across a fixed four-element array and printing the labeled sum.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** Curiously Recurring Template Pattern (CRTP) Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Total equals 5 for the standard cost array
- **Given:** `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** Accumulated with initial `0`
- **Then:** `total == 5`

### TC-02: Scenario 2 label appears in stdout
- **Given:** Program runs to completion
- **When:** `std::cout` statement executes
- **Then:** Output is `"Curiously Recurring Template Pattern Idiom | Scenario 2 | total=5\n"`

### TC-03: Lambda is a pure function with no side effects
- **Given:** Lambda `[](int sum, const Step& s) { return sum + s.cost; }`
- **When:** Called repeatedly on the same inputs
- **Then:** Always returns the same value; no global or static state modified

### TC-04: Accumulation order is left-to-right (as per std::accumulate)
- **Given:** Steps `{1, 1, 2, 1}`
- **When:** Accumulated sequentially
- **Then:** Intermediate sums are `1, 2, 4, 5` in order

### TC-05: `Step` is aggregate-initialised with cost as first member
- **Given:** `Step{2}` constructed
- **When:** `step.cost` is read
- **Then:** Returns `2`; no default initialisation ambiguity

### TC-06: Difference between Scenario 1 and Scenario 2 is label only
- **Given:** Both example-1.cpp and example-2.cpp
- **When:** Run
- **Then:** Both produce `total=5`; only the scenario label differs in stdout

## Edge Cases
- Overflow: sum of costs exceeds `INT_MAX` — undefined behaviour in C++
- Underflow: all-negative costs produce a negative total
- Empty flow (hypothetical): `std::accumulate` returns initial value `0`
- Float costs (hypothetical): rounding errors may accumulate

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Curiously Recurring Template Pattern Idiom | Scenario 2 | total=5\n"`
- `main` returns `0`
