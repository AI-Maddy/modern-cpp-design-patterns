# Test Plan: example-2

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 2 file demonstrates the Strategy pattern with an emphasis on the purity of the sum strategy: the lambda has an empty capture list and produces no side effects, making it a "pure strategy" — its output depends only on its two input arguments, and repeated invocations with the same inputs always return the same result, allowing the strategy to be reused or replaced without any hidden state dependency.

### What to Test & How
- Verify the pure sum strategy applied to `{1, 1, 2, 1}` produces total=5 — accumulate result comparison.
- Verify the Scenario 2 label appears in stdout — exact string check.
- Verify the sum strategy is pure — repeated calls with the same `(sum, Step)` arguments return the same value.
- Verify stdout contains "Strategy Pattern | Scenario 2 | total=5" — stdout capture.
- Verify swapping the sum strategy for a multiply strategy (initial=1) gives result=2 — strategy interchangeability.
- Verify the result variable `total` scope is limited to `main()` — no observable external state mutation.

### How the Test Cases Were Developed
TC-01 is the canonical sum-strategy result. TC-02 checks the Scenario 2 label. TC-03 tests purity of the strategy by confirming deterministic repeated calls — a strategy with captured mutable state could give different results on repeated invocations. TC-04 validates the full output line. TC-05 substitutes a multiply strategy (`1×1×2×1=2` with initial=1) to confirm the result changes, demonstrating the strategy is the variable component. TC-06 verifies no external state mutation, which is required for a pure Strategy implementation.

## Overview
Demonstrates Scenario 2 of the Strategy pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** Strategy
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value 0
- **Then:** The computed total equals 5

### TC-02: Output label is "Scenario 2"
- **Given:** The program runs
- **When:** stdout is captured
- **Then:** The line contains "Scenario 2"

### TC-03: The sum-strategy lambda is pure (no side effects, no captured state)
- **Given:** The lambda has an empty capture list
- **When:** The lambda is invoked multiple times with the same arguments
- **Then:** Returns the same value each time; no global or outer state is changed

### TC-04: Printed output contains the Scenario 2 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Strategy Pattern | Scenario 2 | total=5`

### TC-05: Switching strategy to multiply (initial=1) gives a different result
- **Given:** Hypothetical lambda `[](int prod, const Step& s) { return prod * s.cost; }` with initial=1
- **When:** Applied to `{1, 1, 2, 1}`
- **Then:** Result would be 2 (1×1×2×1=2), emphasizing the sum strategy specifically gives 5

### TC-06: The total variable scope is limited to main
- **Given:** `const int total` declared inside `main()`
- **When:** The variable is used only within `main()`
- **Then:** There is no observable external state mutation

## Edge Cases
- A flow of all ones gives total equal to the array size
- Negative-cost steps are allowed and reduce the total
- All-zero costs give total=0

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Strategy Pattern | Scenario 2 | total=5\n`
- Program exits with return code 0
