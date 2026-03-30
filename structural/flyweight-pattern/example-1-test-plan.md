# Test Plan: example-1.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the Flyweight pattern by treating the `Step` struct definition as shared intrinsic state and each element's `cost` value as extrinsic state. The three `Step{1}` instances share the same intrinsic struct layout (a single `int cost` field), while `Step{2}` carries a different extrinsic cost. `std::accumulate` aggregates the extrinsic costs without duplicating or modifying the shared intrinsic type — the struct definition is reused across all four elements.

### What to Test & How
- Verify `total == 5` after accumulating the four extrinsic costs `{1, 1, 2, 1}` from initial `0`.
- Verify stdout contains `"Flyweight Pattern | Scenario 1 | total=5"` (stdout capture).
- Verify three `Step{1}` instances each contribute `1` as their extrinsic cost, sharing the same intrinsic `Step` struct layout.
- Verify `Step{2}` contributes a distinct extrinsic cost of `2`, demonstrating that extrinsic state can vary per instance.
- Verify `const Step& s` in the lambda confirms read-only access to flyweight data — intrinsic state is not modified.
- Testing approach: stdout capture; value inspection confirming the lambda sees `s.cost` as `1` for three instances and `2` for one; `const`-access verification.

### How the Test Cases Were Developed
TC-01 anchors the total of all extrinsic costs. TC-02 validates the Scenario 1 label. TC-03 frames the three `Step{1}` instances as sharing intrinsic structure, which is the core Flyweight concept — the test verifies that all three contribute the same extrinsic value through the same struct interface. TC-04 targets `Step{2}` as the element with a different extrinsic cost, confirming that extrinsic variability is handled correctly. TC-05 confirms the read-only invariant of flyweight data. TC-06 closes with exit-code verification.

## Overview
Demonstrates the Flyweight Pattern (Scenario 1) by sharing the structural definition of `Step` (intrinsic state) across multiple instances and accumulating their `cost` (extrinsic state) via `std::accumulate`.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Flyweight
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct summation of four Step costs
- **Given:** `constexpr std::array<Step, 4> flow{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` runs with initial `0`
- **Then:** `total` equals `5`

### TC-02: Output line is labeled Flyweight Pattern Scenario 1
- **Given:** `total=5`
- **When:** `std::cout` runs
- **Then:** Stdout contains `"Flyweight Pattern | Scenario 1 | total=5"`

### TC-03: Three Step{1} instances share the same intrinsic structure
- **Given:** Three elements have `cost=1`
- **When:** Their `cost` values are read by the lambda
- **Then:** All three contribute `1` each; the shared type definition is not duplicated in logic

### TC-04: Step{2} provides distinct extrinsic cost
- **Given:** One element has `cost=2`
- **When:** Accumulated
- **Then:** It contributes `2` to the total, distinct from the three `Step{1}` instances

### TC-05: Lambda respects `const` flyweight semantics
- **Given:** `const Step& s` in lambda
- **When:** Lambda accesses `s.cost`
- **Then:** No modification to the flyweight data

### TC-06: Program exits with code 0
- **Given:** Normal execution
- **When:** `main` returns
- **Then:** Exit code is `0`

## Edge Cases
- If all four `Step` instances had `cost=1`, total would be `4`.
- If `Step{2}` were replaced by `Step{0}`, total would be `3`.
- The `constexpr` array is compile-time immutable.

## Expected Outputs / Assertions
- Stdout line: `"Flyweight Pattern | Scenario 1 | total=5"`
- `total == 5`
- Return value of `main` is `0`
