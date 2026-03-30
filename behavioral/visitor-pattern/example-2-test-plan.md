# Test Plan: example-2

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 2 file demonstrates the Visitor pattern with an emphasis on the visitor's independence from the collection size: the lambda visitor does not need to know the total number of `Step` elements upfront — it operates on one element at a time as `std::accumulate` drives the visitation, making the visitor decoupled from the collection's cardinality.

### What to Test & How
- Verify the size-independent visitor accumulates all four Steps `{1, 1, 2, 1}` to total=5 — accumulate result comparison.
- Verify the Scenario 2 label appears in stdout — exact string check.
- Verify the visitor pattern is implemented: each Step is visited by the lambda — cumulative result of all visitations is 5.
- Verify stdout contains "Visitor Pattern | Scenario 2 | total=5" — stdout capture.
- Verify the visitor does not need to know `flow.size()` — lambda has no capture of the array size.
- Verify partial visitation: visiting only the first two Steps `{1, 1}` gives total=2.

### How the Test Cases Were Developed
TC-01 is the canonical visitation result. TC-02 checks the Scenario 2 label. TC-03 confirms the visitor role: each `Step` is visited and the cumulative result of all visitations equals 5. TC-04 validates the full output format. TC-05 specifically tests the visitor's size-independence: a `[]`-capture lambda cannot capture `flow.size()`, so any logic that needs the size would require capturing — confirming no such dependency exists. TC-06 uses a `begin, begin+2` partial-visitation range to test visiting only two elements and confirming the result is the sum of only those two costs (1+1=2).

## Overview
Demonstrates Scenario 2 of the Visitor pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** Visitor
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

### TC-03: The visitor pattern is implemented: each Step is "visited" by the lambda
- **Given:** The lambda receives each `const Step& s` in turn
- **When:** Each visitation completes
- **Then:** The cumulative result (5) is the result of all visitations combined

### TC-04: Printed output contains the Scenario 2 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Visitor Pattern | Scenario 2 | total=5`

### TC-05: The visitor lambda does not need to know the total number of steps upfront
- **Given:** The lambda is stateless and does not capture `flow.size()`
- **When:** Accumulate drives the visitation
- **Then:** The visitor works correctly regardless of array size

### TC-06: Visiting only the first two steps (partial visitation) gives total=2
- **Given:** `std::accumulate(flow.begin(), flow.begin()+2, 0, lambda)`
- **When:** Accumulate visits only the first two Steps
- **Then:** Total equals 2 (costs 1+1)

## Edge Cases
- A visitor that reads a non-existent field would fail at compile time
- A visitor that mutates its accumulator by reference would change the semantics
- Zero-cost Steps are valid objects for visitation; they contribute 0 to the total

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Visitor Pattern | Scenario 2 | total=5\n`
- Program exits with return code 0
