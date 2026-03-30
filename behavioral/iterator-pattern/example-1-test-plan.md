# Test Plan: example-1

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 1 file demonstrates the Iterator pattern directly: `std::accumulate(flow.begin(), flow.end(), ...)` provides the iterator that traverses the `constexpr std::array<Step, 4>` element-by-element from begin to end, and the lambda is the per-element operation applied at each iterator position, accumulating the `cost` field without the caller needing to manage the traversal manually.

### What to Test & How
- Verify that iterating all four `Step` elements produces total=5 — compare accumulate result to 5.
- Verify the iterator traverses all four elements in order — confirm elements visited are cost=1, 1, 2, 1.
- Verify the lambda correctly adds the cost at each iterator position — unit test: running_sum=2, Step{2} → result=4.
- Verify stdout contains "Iterator Pattern | Scenario 1 | total=5" — stdout capture.
- Verify `std::accumulate` uses the standard `begin()`/`end()` iterator protocol — every element between begin and end is visited exactly once.
- Verify the result is stored in `const int total` before printing.

### How the Test Cases Were Developed
TC-01 is the primary end-to-end iteration result from the `flow` data. TC-02 was developed to confirm sequential iterator traversal order — the pattern's key property is that elements are visited in iterator sequence, so verifying the visit order (1, 1, 2, 1) confirms the iterator pattern is correctly implemented. TC-03 isolates the lambda to test the per-position operation independently. TC-04 checks the Scenario 1 label. TC-05 specifically tests the `begin()`/`end()` iterator protocol contract, which is the mechanism through which the Iterator pattern is realised here. TC-06 verifies the `const int total` binding to confirm the iteration result is captured correctly.

## Overview
Demonstrates Scenario 1 of the Iterator pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Iterator
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value 0 and a cost-summing lambda
- **Then:** The computed total equals 5

### TC-02: Iterator traverses all four elements in order
- **Given:** `flow.begin()` and `flow.end()` span four elements
- **When:** `std::accumulate` advances the iterator from begin to end
- **Then:** All four Step costs are visited: 1, 1, 2, 1

### TC-03: Lambda correctly adds step cost to running sum at each iteration step
- **Given:** Running sum of 2 and `Step{2}`
- **When:** Lambda is called
- **Then:** Returns 4

### TC-04: Printed output contains the Scenario 1 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Iterator Pattern | Scenario 1 | total=5`

### TC-05: std::accumulate uses the standard iterator protocol (begin/end)
- **Given:** `std::array` exposes begin() and end() iterators
- **When:** `std::accumulate(flow.begin(), flow.end(), ...)` is called
- **Then:** Every element between begin and end is visited exactly once

### TC-06: Total is computed before printing, stored as const int
- **Given:** `const int total = std::accumulate(...)`
- **When:** The value is used in the cout statement
- **Then:** The printed value equals the accumulate result, which is 5

## Edge Cases
- `flow.begin() == flow.end()` for an empty array returns the initial value 0
- Iterator invalidation is not a concern since the array is constexpr and immutable
- The cost field type (int) is wide enough for all values in the test data

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Iterator Pattern | Scenario 1 | total=5\n`
- Program exits with return code 0
