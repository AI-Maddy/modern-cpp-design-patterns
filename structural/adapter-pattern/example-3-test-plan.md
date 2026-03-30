# Test Plan: example-3.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example shows the Adapter pattern through `std::accumulate` and a cost-extracting lambda that bridges the gap between the `Step` struct's single `cost` member and the integer accumulation interface. Each call to `apply` in the main pattern is mirrored here by a lambda invocation that "adapts" one `Step` into an integer, allowing `std::accumulate` to work over a domain type it has no built-in knowledge of.

### What to Test & How
- Verify `total == 5` for the fixed `constexpr` array `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial accumulator `0`.
- Verify stdout line is exactly `"Adapter Pattern | Scenario 3 | total=5"` (stdout capture to distinguish from Scenarios 1 and 2).
- Verify accumulation processes elements left-to-right, producing intermediate sums `0, 1, 2, 4, 5`.
- Verify the lambda is a pure function with no captured state — calling it twice with the same arguments yields the same result.
- Verify the `"Scenario 3"` label uniquely identifies this file's output within the scenario set.
- Testing approach: stdout capture for the output format; unit-level lambda testing with pairs `(0, Step{1})`, `(1, Step{1})`, `(2, Step{2})`, `(4, Step{1})` to validate each adaptation step individually.

### How the Test Cases Were Developed
TC-01 anchors the test against the ground-truth sum `5`. TC-02 verifies the output label, since all five scenario files share identical logic and differ only in the scenario number. TC-03 traces the accumulation order to confirm `std::accumulate` passes elements in `begin()`-to-`end()` order rather than reverse or random order. TC-04 covers the purity guarantee of the adapter lambda to ensure it has no hidden state. TC-05 was chosen specifically to guard against cross-file scenario-label mixups. TC-06 closes the test surface with a termination check.

## Overview
Demonstrates the Adapter Pattern (Scenario 3) by accumulating the `cost` field of a fixed four-element `Step` array using `std::accumulate`, then printing the total to stdout.

## Unit Under Test
- **File:** `example-3.cpp`
- **Pattern:** Adapter
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct summation of four Step costs
- **Given:** A `constexpr` array of `Step` values with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value `0` and the summing lambda
- **Then:** `total` equals `5`

### TC-02: Output string matches expected pattern for Scenario 3
- **Given:** The accumulation completes with `total=5`
- **When:** `std::cout` prints the result
- **Then:** The line `"Adapter Pattern | Scenario 3 | total=5"` appears on stdout

### TC-03: Accumulation order follows array declaration order
- **Given:** The array is declared as `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` iterates from `begin()` to `end()`
- **Then:** Elements are processed left-to-right; partial sums are `0,1,2,4,5`

### TC-04: Lambda is a pure function with no external state
- **Given:** The lambda captures nothing from the enclosing scope
- **When:** Invoked with any two valid `(int, const Step&)` arguments
- **Then:** The return value equals `sum + s.cost` with no side effects

### TC-05: Scenario label "3" distinguishes output from other scenarios
- **Given:** Multiple scenario files share the same array and algorithm
- **When:** This file's `main` runs
- **Then:** The label `Scenario 3` in the output uniquely identifies this executable's output

### TC-06: Program exits normally with code 0
- **Given:** All operations succeed without exceptions
- **When:** `main` returns `0`
- **Then:** The process exit code is `0`

## Edge Cases
- If a `Step` had `cost = INT_MAX`, integer overflow could occur; the current inputs avoid this.
- An empty array range (if `begin() == end()`) would return the initial accumulator value `0`.
- The `constexpr` qualifier ensures array contents are fixed at compile time; no runtime mutation is possible.

## Expected Outputs / Assertions
- Stdout line: `"Adapter Pattern | Scenario 3 | total=5"`
- `total == 5`
- Return value of `main` is `0`
