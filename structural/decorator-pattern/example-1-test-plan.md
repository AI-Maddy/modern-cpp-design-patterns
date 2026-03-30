# Test Plan: example-1.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the Decorator concept by layering a cost-accumulation behavior onto each `Step` in the `flow` array via a lambda. The lambda acts as the decorator: it adds the `cost` field extraction to the basic integer-summation capability of `std::accumulate`, enriching the algorithm's behavior without modifying the `Step` struct itself. Each `Step` remains a plain data object; the decorating lambda adds the read-and-add behavior at the point of composition.

### What to Test & How
- Verify `total == 5` after the decorated accumulation over `{Step{1}, Step{1}, Step{2}, Step{1}}` starting from `0`.
- Verify stdout contains `"Decorator Pattern | Scenario 1 | total=5"` (stdout capture).
- Verify each `Step`'s cost is independently extracted and added by the decorator lambda, with no interference between steps.
- Verify the accumulator grows monotonically from `0` to `5` when all costs are positive — consistent with the decorator only adding, never subtracting.
- Verify `const Step& s` in the lambda enforces read-only decoration — the decorator adds behavior but does not mutate the decorated object.
- Testing approach: stdout capture; unit-level testing of the lambda decorator with each `(sum, Step)` pair; monotonicity check on partial sums.

### How the Test Cases Were Developed
TC-01 establishes the total that the decorator chain produces. TC-02 validates the Scenario 1 output label. TC-03 tests independence of each decorated `Step` contribution — a regression guard for any bug that would make one step's decoration affect another. TC-04 leverages the all-positive-cost property to verify monotonic accumulation, which is a property unique to this input configuration and worth stating explicitly. TC-05 verifies the `const`-access invariant of the decorator. TC-06 provides the exit-code check.

## Overview
Demonstrates the Decorator Pattern (Scenario 1) by layering cost accumulation over a sequence of `Step` items using `std::accumulate`, mirroring the decorator concept of adding behavior to elements uniformly.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Decorator
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct summation of four Step costs
- **Given:** `constexpr std::array<Step, 4> flow{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` is called with initial `0`
- **Then:** `total` equals `5`

### TC-02: Output line is labeled Decorator Pattern Scenario 1
- **Given:** `total=5`
- **When:** `std::cout` runs
- **Then:** Stdout contains `"Decorator Pattern | Scenario 1 | total=5"`

### TC-03: Each Step's cost is independently added
- **Given:** Steps have individual costs `1,1,2,1`
- **When:** Accumulated one by one
- **Then:** Each contributes its `cost` without interference from other steps

### TC-04: Accumulator starts at 0 and grows monotonically with positive costs
- **Given:** Initial value `0`; all costs are positive
- **When:** Accumulation proceeds
- **Then:** Each intermediate sum is greater than or equal to the previous

### TC-05: Lambda accesses `s.cost` read-only
- **Given:** `const Step& s` in lambda
- **When:** Lambda executes
- **Then:** No write to `s.cost`; `flow` is unmodified

### TC-06: Program exits with code 0
- **Given:** No errors
- **When:** `main` returns
- **Then:** Exit code is `0`

## Edge Cases
- A `Step` with `cost=0` neither increases nor decreases the total.
- `Step` with negative `cost` would decrease the total.
- The compile-time fixed array prevents any out-of-range access.

## Expected Outputs / Assertions
- Stdout line: `"Decorator Pattern | Scenario 1 | total=5"`
- `total == 5`
- Return value of `main` is `0`
