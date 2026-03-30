# Test Plan: example-3

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 3 file demonstrates the State pattern with emphasis on the semantics of the binary operator: the lambda `[](int sum, const Step& s) { return sum + s.cost; }` uses the `+` operator to combine the accumulated state total with each state's cost, and this operator is both commutative and associative over integers, meaning the state traversal order does not affect correctness even though `std::accumulate` is left-to-right.

### What to Test & How
- Verify the `+`-operator-based state accumulation of `{1, 1, 2, 1}` produces total=5 — accumulate result comparison.
- Verify the Scenario 3 label appears in stdout — exact string check.
- Verify the lambda implements `+` semantics — integer addition is the binary operator applied at each state.
- Verify stdout contains "State Pattern | Scenario 3 | total=5" — stdout capture.
- Verify the iterator range `[begin, end)` covers exactly 4 elements — `std::distance(begin, end) == 4`.
- Verify cross-scenario consistency — all five State examples produce total=5.

### How the Test Cases Were Developed
TC-01 is the canonical `+`-operator accumulation result. TC-02 checks the Scenario 3 label. TC-03 highlights that the binary operator is specifically `+` (not `-`, `*`, or any other operation), which is the state-transition function applied at each step — this characterises the state-accumulation semantics. TC-04 validates the full output format. TC-05 checks the iterator distance to confirm exactly 4 states are in the range. TC-06 confirms cross-scenario consistency for the five-scenario State series.

## Overview
Demonstrates Scenario 3 of the State pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-3.cpp`
- **Pattern:** State
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value 0
- **Then:** The computed total equals 5

### TC-02: Scenario 3 label appears in output
- **Given:** The program runs
- **When:** stdout is captured
- **Then:** The line contains "Scenario 3"

### TC-03: `std::accumulate` uses the `+` operator semantics via the lambda
- **Given:** Lambda `[](int sum, const Step& s) { return sum + s.cost; }`
- **When:** The lambda is substituted in as the binary operator
- **Then:** Semantics match integer addition applied to each step cost

### TC-04: Printed output contains the Scenario 3 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `State Pattern | Scenario 3 | total=5`

### TC-05: The array iterator range `[begin, end)` covers exactly 4 elements
- **Given:** `flow.begin()` and `flow.end()` from a size-4 array
- **When:** `std::distance(flow.begin(), flow.end())` is computed
- **Then:** Distance is 4

### TC-06: Scenario 3 result is numerically identical to all other scenario results
- **Given:** All five state example files use `{1, 1, 2, 1}`
- **When:** Each is run
- **Then:** All produce `total=5`

## Edge Cases
- An array of one element with cost=5 gives total=5
- Array size 0 (using a different compile-time constant) produces total=0
- Costs can safely go negative; total would decrease accordingly

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `State Pattern | Scenario 3 | total=5\n`
- Program exits with return code 0
