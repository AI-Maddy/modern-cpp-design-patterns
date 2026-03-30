# Test Plan: example-1

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 1 file demonstrates the Strategy pattern by making the binary operation passed to `std::accumulate` the pluggable strategy: the lambda `[](int sum, const Step& s) { return sum + s.cost; }` is the "sum strategy" that defines how to combine a running total with each `Step`'s cost, and this strategy could be swapped out for a different operation (subtract, multiply, max) without changing the data or the iteration structure.

### What to Test & How
- Verify the sum strategy applied to `{1, 1, 2, 1}` produces total=5 — accumulate result comparison.
- Verify the lambda is the pluggable strategy — confirm it serves as the binary operation argument.
- Verify that swapping the sum strategy for a subtraction strategy would give a different result (-5 with initial=0) — demonstrates the strategy is interchangeable.
- Verify stdout contains "Strategy Pattern | Scenario 1 | total=5" — stdout capture.
- Verify all four steps are processed by the sum strategy — lambda called 4 times.
- Verify that a max strategy applied to the same data would give result=2 (max cost), not 5.

### How the Test Cases Were Developed
TC-01 is the sum-strategy result for the canonical `{1, 1, 2, 1}` data. TC-02 establishes the lambda as the strategy argument by characterising its role in the accumulate call. TC-03 and TC-06 were derived by substituting alternative strategies (subtraction, max) on the same data to confirm the result depends on the strategy, not on any fixed value — this is the key test for interchangeability. TC-04 checks the Scenario 1 label. TC-05 confirms all four elements are processed by the active strategy.

## Overview
Demonstrates Scenario 1 of the Strategy pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Strategy
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value 0
- **Then:** The computed total equals 5

### TC-02: Lambda serves as the pluggable strategy for combining step costs
- **Given:** The lambda `[](int sum, const Step& s) { return sum + s.cost; }`
- **When:** It is passed to `std::accumulate` as the binary operation
- **Then:** The "addition strategy" is applied to each element

### TC-03: Swapping the lambda for a subtraction strategy would give a different result
- **Given:** Hypothetical lambda `[](int sum, const Step& s) { return sum - s.cost; }` with initial=0
- **When:** Applied to `{1, 1, 2, 1}`
- **Then:** Result would be -5, demonstrating the strategy is swappable

### TC-04: Printed output contains the Scenario 1 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Strategy Pattern | Scenario 1 | total=5`

### TC-05: All four steps are processed by the strategy
- **Given:** Four-element flow array
- **When:** The lambda is applied to all elements
- **Then:** Lambda is called 4 times, once per step

### TC-06: Using a max-strategy instead of sum would give a different result
- **Given:** Hypothetical lambda `[](int m, const Step& s) { return std::max(m, s.cost); }` with initial=0
- **When:** Applied to `{1, 1, 2, 1}`
- **Then:** Result would be 2 (the maximum cost), showing the lambda is the variable strategy

## Edge Cases
- A zero-cost step contributes nothing to the sum strategy result
- A single-element array returns the sum of the initial value and that element's cost
- Negative cost steps reduce the sum

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Strategy Pattern | Scenario 1 | total=5\n`
- Program exits with return code 0
