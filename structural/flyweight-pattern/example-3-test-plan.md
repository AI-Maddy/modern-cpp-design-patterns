# Test Plan: example-3.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the Flyweight pattern by making the reuse of the `Step` struct definition across all four instances explicit: `Step` is defined once and its intrinsic layout (a single `cost` field) is applied uniformly when the lambda extracts each instance's extrinsic cost. Because the input is `constexpr`, the flyweight's extrinsic cost values are fixed at compile time, and the aggregated total `5` is deterministic and verifiable across any number of program runs.

### What to Test & How
- Verify `total == 5` for `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial `0`.
- Verify stdout contains `"Flyweight Pattern | Scenario 3 | total=5"` (stdout capture).
- Verify the `Step` intrinsic type is reused without redefinition — all four instances are processed through the same lambda parameter type `const Step&`.
- Verify the accumulated total is deterministic: `constexpr` inputs guarantee `total == 5` on every run.
- Verify the lambda is invoked exactly 4 times for the 4-element array.
- Testing approach: stdout capture; `constexpr`-derived determinism assertion; invocation-count reasoning.

### How the Test Cases Were Developed
TC-01 anchors the extrinsic total. TC-02 validates the Scenario 3 label. TC-03 makes the Flyweight's intrinsic-reuse property testable by observing that all four instances are accessed through the same `const Step&` parameter — any intrinsic-type divergence would manifest as a compile error or different field layout. TC-04 formalizes determinism, which is the highest-confidence property when all inputs are `constexpr`. TC-05 counts invocations as a direct check on the traversal completeness. TC-06 provides the exit-code check.

## Overview
Demonstrates the Flyweight Pattern (Scenario 3) by reusing the `Step` type definition across multiple instances and accumulating their `cost` via `std::accumulate`.

## Unit Under Test
- **File:** `example-3.cpp`
- **Pattern:** Flyweight
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct summation of four Step costs
- **Given:** `constexpr std::array<Step, 4> flow{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` runs
- **Then:** `total` equals `5`

### TC-02: Output line is labeled Scenario 3
- **Given:** `total=5`
- **When:** `std::cout` runs
- **Then:** Stdout contains `"Flyweight Pattern | Scenario 3 | total=5"`

### TC-03: Intrinsic Step type is reused without redefinition
- **Given:** `Step` is defined once and instantiated four times
- **When:** All four instances are used
- **Then:** The same struct layout handles all cases

### TC-04: Accumulation produces a deterministic result
- **Given:** `constexpr` inputs
- **When:** Program runs any number of times
- **Then:** `total` is always `5`

### TC-05: Lambda is invoked 4 times for a 4-element array
- **Given:** `flow.begin()` to `flow.end()` covers 4 elements
- **When:** `std::accumulate` runs
- **Then:** Lambda is called exactly 4 times

### TC-06: Program exits with code 0
- **Given:** No exceptions
- **When:** `main` returns
- **Then:** Exit code is `0`

## Edge Cases
- Reordering elements to `{Step{2}, Step{1}, Step{1}, Step{1}}` would not change the total.
- A single `Step{5}` element would give `total=5`.
- The `const Step&` parameter prevents mutation of shared flyweight data.

## Expected Outputs / Assertions
- Stdout line: `"Flyweight Pattern | Scenario 3 | total=5"`
- `total == 5`
- Return value of `main` is `0`
