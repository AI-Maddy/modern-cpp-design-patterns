# Test Plan: example-3

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 3 file demonstrates the Strategy pattern by showing the decoupling between data and algorithm: the `flow` array contains `Step` objects (the data) and the lambda is the strategy (the algorithm) passed at the call site to `std::accumulate` — the strategy is not baked into the Step struct and could be replaced at compile time without modifying the data, exemplifying the Strategy pattern's core separation of concerns.

### What to Test & How
- Verify the decoupled sum strategy applied to `{1, 1, 2, 1}` produces total=5 — accumulate result comparison.
- Verify the Scenario 3 label appears in stdout — exact string check.
- Verify the strategy is supplied externally — the lambda is the binary operation argument at the call site, not embedded in `Step`.
- Verify stdout contains "Strategy Pattern | Scenario 3 | total=5" — stdout capture.
- Verify the strategy processes elements left-to-right — running totals are 1, 2, 4, 5.
- Verify the sum strategy gives the same result on a reversed data array `{1, 2, 1, 1}` (commutativity).

### How the Test Cases Were Developed
TC-01 is the primary sum-strategy result from the `flow` data. TC-02 checks the Scenario 3 label. TC-03 characterises the call-site strategy injection: the lambda is supplied externally to `std::accumulate`, not embedded in the `Step` data type — this is the defining structural test for the Strategy pattern. TC-04 validates the full output format. TC-05 traces the left-to-right processing order to confirm the strategy's execution sequence. TC-06 reverses the data array to demonstrate commutativity: the sum strategy produces the same total regardless of element order.

## Overview
Demonstrates Scenario 3 of the Strategy pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-3.cpp`
- **Pattern:** Strategy
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value 0
- **Then:** The computed total equals 5

### TC-02: Output label is "Scenario 3"
- **Given:** The program runs
- **When:** stdout is captured
- **Then:** The line contains "Scenario 3"

### TC-03: The binary operation (sum strategy) is passed at the call site, not baked into the data
- **Given:** The `flow` array contains Step objects, not operations
- **When:** `std::accumulate` is called with the lambda
- **Then:** The combination strategy is supplied externally via the lambda argument

### TC-04: Printed output contains the Scenario 3 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Strategy Pattern | Scenario 3 | total=5`

### TC-05: Accumulate processes elements in the order they appear in the array
- **Given:** Array `{1, 1, 2, 1}` processed left-to-right
- **When:** The lambda is applied
- **Then:** Running totals are 1, 2, 4, 5 in that order

### TC-06: Identical strategy applied to a reversed array gives the same total
- **Given:** Array `{1, 2, 1, 1}` (reversed)
- **When:** Sum strategy is applied
- **Then:** Total equals 5 (addition is commutative)

## Edge Cases
- Empty range returns the initial accumulator value
- The strategy lambda must not throw exceptions for the canonical test data
- Changing the lambda to return a constant would produce the initial + (count * constant) result

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Strategy Pattern | Scenario 3 | total=5\n`
- Program exits with return code 0
