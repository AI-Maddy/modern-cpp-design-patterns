# Test Plan: example-4.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the Facade concept with a focus on the ordered delivery of cost values to the facade: the lambda receives costs `1, 1, 2, 1` in that exact order during the single `std::accumulate` call, and the facade must forward each element value faithfully to produce `total=5`. The client simply calls the facade once and observes the result; the internal ordering of element delivery is an implementation detail the facade handles transparently.

### What to Test & How
- Verify `total == 5` for `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial `0`.
- Verify stdout emits `"Facade Pattern | Scenario 4 | total=5"` (stdout capture).
- Verify the iterator range `[begin, end)` is non-empty, confirming the facade does real work (not a trivial early-return).
- Verify the lambda sees element costs in array declaration order `1, 1, 2, 1`.
- Verify the `"Scenario 4"` label uniquely identifies this file within the five-scenario facade set.
- Testing approach: stdout capture; non-empty-range assertion; element-order trace by unit-testing the lambda with `(0,Step{1})→1`, `(1,Step{1})→2`, `(2,Step{2})→4`, `(4,Step{1})→5`.

### How the Test Cases Were Developed
TC-01 pins the facade total. TC-02 validates the Scenario 4 label. TC-03 tests the non-empty-range precondition for the facade call — if `begin() == end()`, the facade would return `0` without invoking the lambda at all, which is a boundary case worth calling out explicitly. TC-04 traces element delivery order, confirming the facade passes elements in the expected sequence (left-to-right in the array). TC-05 validates label uniqueness. TC-06 closes with exit-code verification.

## Overview
Demonstrates the Facade Pattern (Scenario 4) by providing a simplified accumulation interface over `Step` objects and printing the aggregated total.

## Unit Under Test
- **File:** `example-4.cpp`
- **Pattern:** Facade
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct summation of four Step costs
- **Given:** `constexpr std::array<Step, 4> flow{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` runs
- **Then:** `total` equals `5`

### TC-02: Output line is labeled Scenario 4
- **Given:** `total=5`
- **When:** `std::cout` runs
- **Then:** Stdout contains `"Facade Pattern | Scenario 4 | total=5"`

### TC-03: Iterator range [begin, end) is non-empty
- **Given:** Array size is 4
- **When:** `begin() != end()` is checked
- **Then:** Condition is `true`; accumulation does work

### TC-04: Lambda receives each Step in declaration order
- **Given:** Elements at indices 0–3 are `Step{1}, Step{1}, Step{2}, Step{1}`
- **When:** Lambda is called for each element
- **Then:** `s.cost` values seen in order are `1, 1, 2, 1`

### TC-05: Scenario 4 output is unique in the facade example set
- **Given:** Scenarios 1–5 all differ only in their numeric label
- **When:** This program runs
- **Then:** Output contains exactly `"Scenario 4"`

### TC-06: Program exits with code 0
- **Given:** No errors
- **When:** `main` returns
- **Then:** Exit code is `0`

## Edge Cases
- An array of `Step{INT_MAX/4}` elements would produce near-`INT_MAX` sums; overflow would occur. Current inputs are safe.
- A single-element array `{Step{5}}` would give `total=5`.
- An all-negative-cost array would give a negative total.

## Expected Outputs / Assertions
- Stdout line: `"Facade Pattern | Scenario 4 | total=5"`
- `total == 5`
- Return value of `main` is `0`
