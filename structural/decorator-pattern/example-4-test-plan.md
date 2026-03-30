# Test Plan: example-4.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the Decorator pattern by emphasizing the zero-initial-value contract: the decorator chain starts with an undecorated base value of `0`, and each `Step` decorates the running sum by adding its `cost`. The first lambda invocation `(0, Step{1}) → 1` is the foundational decoration step, confirming the decorator starts from the correct baseline before any `Step` enrichment occurs.

### What to Test & How
- Verify `total == 5` for `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial accumulator `0`.
- Verify stdout emits `"Decorator Pattern | Scenario 4 | total=5"` (stdout capture).
- Verify the initial accumulator value is `0` and the first decoration step produces `1`.
- Verify `flow` is immutable throughout decoration — `constexpr` prevents any decorator from writing back to the source `Step`.
- Verify the output format includes `"Decorator Pattern"`, `"Scenario 4"`, and `"total=5"` separated by ` | `.
- Testing approach: stdout capture; first-invocation unit test `(0, Step{1}) → 1`; output-format string inspection for pipe separators.

### How the Test Cases Were Developed
TC-01 pins the accumulated total. TC-02 validates the Scenario 4 label. TC-03 targets the initial-value boundary specifically: the decorator chain's correctness depends on the undecorated base being `0`, and this test confirms the first decoration step returns `1` rather than any other value that would indicate a non-zero initialization. TC-04 formalizes the `constexpr` immutability guarantee. TC-05 decomposes the output format into its three pipe-separated fields — an assertion that catches formatting regressions. TC-06 provides the exit-code assertion.

## Overview
Demonstrates the Decorator Pattern (Scenario 4) by layering cost accumulation over a sequence of `Step` items using `std::accumulate`.

## Unit Under Test
- **File:** `example-4.cpp`
- **Pattern:** Decorator
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct summation of four Step costs
- **Given:** `constexpr std::array<Step, 4> flow{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` processes all elements
- **Then:** `total` equals `5`

### TC-02: Output line is labeled Scenario 4
- **Given:** `total=5`
- **When:** `std::cout` runs
- **Then:** Stdout contains `"Decorator Pattern | Scenario 4 | total=5"`

### TC-03: Correct initial accumulator value
- **Given:** Third argument to `std::accumulate` is `0`
- **When:** First lambda invocation occurs
- **Then:** `sum` is `0` and `s.cost` is `1`, yielding partial sum `1`

### TC-04: The `flow` array is immutable throughout execution
- **Given:** `flow` declared `constexpr`
- **When:** Program runs
- **Then:** Array contents remain `{1,1,2,1}` after accumulate completes

### TC-05: Output format includes all three fields separated by pipes
- **Given:** `std::cout` statement
- **When:** Output is captured
- **Then:** Line contains `"Decorator Pattern"`, `"Scenario 4"`, and `"total=5"` separated by ` | `

### TC-06: Program exits with code 0
- **Given:** Successful run
- **When:** `main` returns
- **Then:** Exit code is `0`

## Edge Cases
- If the array had 0 elements, the initial accumulator `0` would be returned unchanged.
- A very large array with all `Step{1}` would eventually overflow `int`, but the current 4-element array is safe.
- `Step` with `cost` equal to `INT_MIN` would cause underflow when summed with other values.

## Expected Outputs / Assertions
- Stdout line: `"Decorator Pattern | Scenario 4 | total=5"`
- `total == 5`
- Return value of `main` is `0`
