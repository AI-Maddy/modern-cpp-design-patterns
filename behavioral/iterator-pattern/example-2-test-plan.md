# Test Plan: example-2

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 2 file demonstrates the Iterator pattern with an emphasis on memory efficiency: the `constexpr std::array<Step, 4>` is stack-allocated (no heap usage), and the iterator provided by begin/end traverses contiguous memory without requiring a heap-allocated container, making the pattern demonstrable with zero dynamic allocation overhead.

### What to Test & How
- Verify traversing all four elements via begin/end iterator gives total=5 — accumulate result comparison.
- Verify the Scenario 2 label appears in stdout — exact string check.
- Verify traversal implements a left-fold: `std::accumulate` folds elements left-to-right — running totals 1, 2, 4, 5.
- Verify stdout contains "Iterator Pattern | Scenario 2 | total=5" — stdout capture.
- Verify the `constexpr` array is stack-allocated — no heap allocation occurs for the iterated container.
- Verify the lambda uses `const Step& s` to avoid per-element copies during iteration.

### How the Test Cases Were Developed
TC-01 is the canonical total from iterating the four-element array. TC-02 checks the Scenario 2 label. TC-03 was derived from the fold-left semantics of `std::accumulate`: the running totals 1, 2, 4, 5 confirm the iterator advances in the correct order and the fold applies left-to-right. TC-04 validates the complete output line. TC-05 targets the stack-allocation property of `constexpr std::array`, which is relevant to the Iterator pattern's memory model in this file. TC-06 tests the const-reference parameter to confirm the iterator-driven traversal does not make unnecessary copies.

## Overview
Demonstrates Scenario 2 of the Iterator pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** Iterator
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value 0
- **Then:** The computed total equals 5

### TC-02: Scenario label in output is "Scenario 2"
- **Given:** The program runs
- **When:** stdout is captured
- **Then:** The line contains "Scenario 2" and the correct total

### TC-03: std::accumulate with a lambda behaves like a fold-left over the iterator range
- **Given:** Initial=0 and sequence [1, 1, 2, 1]
- **When:** Each element is folded in left-to-right order
- **Then:** Running totals are 1, 2, 4, 5 giving final result 5

### TC-04: Printed output contains the Scenario 2 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Iterator Pattern | Scenario 2 | total=5`

### TC-05: The constexpr array is stack-allocated with zero heap usage
- **Given:** `constexpr std::array<Step, 4>` declared inside `main()`
- **When:** The program executes
- **Then:** No heap allocation occurs for the array; it lives on the stack or in BSS

### TC-06: Lambda parameter `s` is passed by const reference to avoid copies
- **Given:** The lambda signature `[](int sum, const Step& s)`
- **When:** Each step is processed
- **Then:** No Step copy is constructed inside the lambda

## Edge Cases
- Iterating from `flow.begin()+1` to `flow.end()` skips the first step and gives total=4
- Passing `nullptr` iterators is undefined behaviour and must not be done
- An array of size 1 gives total equal to the single step's cost

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Iterator Pattern | Scenario 2 | total=5\n`
- Program exits with return code 0
