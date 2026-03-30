# Test Plan: example-2.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example reinforces the Flyweight pattern by showing that the `Step` type is defined once and instantiated four times — demonstrating type-level intrinsic sharing. `std::accumulate` aggregates the extrinsic `cost` values across all four instances without creating any per-instance type copies, embodying the Flyweight principle that intrinsic structure is shared while extrinsic values vary. The lambda is invoked exactly four times, one per flyweight instance in the collection.

### What to Test & How
- Verify `total == 5` after accumulating extrinsic costs `{1, 1, 2, 1}` starting from `0`.
- Verify stdout emits `"Flyweight Pattern | Scenario 2 | total=5"` (stdout capture).
- Verify `std::accumulate` iterates exactly four times — one lambda invocation per flyweight instance.
- Verify the initial accumulator `0` is the starting extrinsic total, before any flyweight cost is contributed.
- Verify the Scenario 2 label distinguishes this output from Scenario 1.
- Testing approach: stdout capture; invocation-count reasoning based on the fixed four-element array; initial-value check `0 + Step{1}.cost = 1`.

### How the Test Cases Were Developed
TC-01 pins the combined extrinsic total. TC-02 validates the Scenario 2 label. TC-03 counts lambda invocations — each invocation processes one flyweight instance, so the count directly reflects the number of flyweight objects used. TC-04 tests the initial-value boundary: the accumulated extrinsic total starts at `0` before any flyweight contributes, and the first invocation must add `1` rather than starting from an arbitrary value. TC-05 validates label uniqueness. TC-06 closes with the exit-code check.

## Overview
Demonstrates the Flyweight Pattern (Scenario 2) by reusing the `Step` type definition across multiple instances and accumulating their `cost` via `std::accumulate`.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** Flyweight
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct summation of four Step costs
- **Given:** `constexpr std::array<Step, 4> flow{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` runs
- **Then:** `total` equals `5`

### TC-02: Output line is labeled Scenario 2
- **Given:** `total=5`
- **When:** `std::cout` runs
- **Then:** Stdout contains `"Flyweight Pattern | Scenario 2 | total=5"`

### TC-03: Accumulate traverses all elements
- **Given:** Four elements in the array
- **When:** `std::accumulate` runs from `begin()` to `end()`
- **Then:** Lambda is invoked exactly 4 times

### TC-04: Initial accumulator value is 0
- **Given:** Third argument to `std::accumulate` is `0`
- **When:** Lambda first executes
- **Then:** `sum` starts at `0`

### TC-05: Scenario 2 output is distinguishable from Scenario 1
- **Given:** Scenarios 1 and 2 share identical logic
- **When:** Scenario 2 runs
- **Then:** Output contains `"Scenario 2"` not `"Scenario 1"`

### TC-06: Program exits normally
- **Given:** No errors
- **When:** `main` returns `0`
- **Then:** Exit code is `0`

## Edge Cases
- An array with 0 elements would give `total=0`.
- An array with all `Step{2}` would give `total=8`.
- The `int` type for `cost` means maximum total before overflow is bounded by `INT_MAX`.

## Expected Outputs / Assertions
- Stdout line: `"Flyweight Pattern | Scenario 2 | total=5"`
- `total == 5`
- Return value of `main` is `0`
