# Test Plan: example-4

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 4 file demonstrates the Iterator pattern by showing that `std::array` exposes random-access iterators (a superset of the InputIterator category required by `std::accumulate`), and the iterator-based traversal of the four `Step` elements produces the correct accumulated cost total, with the Scenario 4 label confirming this is the fourth variation in the series.

### What to Test & How
- Verify the iterator-based traversal of `{1, 1, 2, 1}` produces total=5 — accumulate result comparison.
- Verify the Scenario 4 label appears in stdout — exact string check.
- Verify `std::accumulate` requires only InputIterator, and `std::array` provides random-access iterators — compilation and correct result confirms the contract.
- Verify stdout contains "Iterator Pattern | Scenario 4 | total=5" — stdout capture.
- Verify sensitivity: changing `flow[0].cost` from 1 to 0 reduces total to 4.
- Verify `std::array` iterators satisfy LegacyInputIterator requirements — compatible with any standard algorithm expecting InputIterators.

### How the Test Cases Were Developed
TC-01 is the canonical iteration result. TC-02 checks the Scenario 4 label. TC-03 was included to highlight the iterator category contract: `std::accumulate` requires InputIterator, and `std::array` providing random-access iterators (a strictly stronger guarantee) means the use is well-formed. TC-04 validates the full output line. TC-05 is a sensitivity test changing `flow[0]` from cost=1 to cost=0, giving total=4 — this verifies the first element is not skipped by the iterator. TC-06 confirms the iterator category compatibility at a conceptual level.

## Overview
Demonstrates Scenario 4 of the Iterator pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-4.cpp`
- **Pattern:** Iterator
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value 0
- **Then:** The computed total equals 5

### TC-02: Output label is "Scenario 4"
- **Given:** The program runs
- **When:** stdout is captured
- **Then:** The line contains "Scenario 4"

### TC-03: std::accumulate requires only an InputIterator from the container
- **Given:** `std::array` provides random-access iterators (a superset of InputIterator)
- **When:** `std::accumulate` operates over the array range
- **Then:** The function compiles and runs correctly

### TC-04: Printed output contains the Scenario 4 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Iterator Pattern | Scenario 4 | total=5`

### TC-05: Changing array element 0 from cost=1 to cost=0 reduces total to 4
- **Given:** Hypothetical array `{0, 1, 2, 1}`
- **When:** Accumulate runs
- **Then:** Total equals 4

### TC-06: Array iterators satisfy LegacyInputIterator requirements
- **Given:** `flow.begin()` and `flow.end()` from a `std::array`
- **When:** Passed to any standard algorithm expecting InputIterators
- **Then:** The algorithm compiles and runs without error

## Edge Cases
- Reversing the array `{1, 2, 1, 1}` produces the same total of 5 (commutativity)
- A two-element array `{2, 3}` produces total=5, the same numeric output as the canonical array
- Empty range iterator pair gives initial value 0

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Iterator Pattern | Scenario 4 | total=5\n`
- Program exits with return code 0
