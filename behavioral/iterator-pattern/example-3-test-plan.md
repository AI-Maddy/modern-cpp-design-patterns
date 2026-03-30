# Test Plan: example-3

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 3 file demonstrates the Iterator pattern with a focus on the associativity of the per-element operation: the lambda implements integer addition, which is both commutative and associative, so the total produced by left-to-right iteration over `{1, 1, 2, 1}` is guaranteed to equal 5 regardless of any hypothetical grouping of iterations — confirming that the iterator-driven accumulation is mathematically sound.

### What to Test & How
- Verify the full iterator traversal of `{1, 1, 2, 1}` produces total=5 — accumulate result comparison.
- Verify the iterator advances one position per element — exactly four increments from begin() to end().
- Verify addition associativity: any grouping of the four-element sum gives the same total of 5.
- Verify stdout contains "Iterator Pattern | Scenario 3 | total=5" — stdout capture.
- Verify the `const int total` binding captures the result of the full traversal and remains 5 for the rest of `main()`.
- Verify cross-scenario consistency — all five Iterator examples produce total=5.

### How the Test Cases Were Developed
TC-01 is the primary iteration result. TC-02 was derived by analysing the iterator advance behaviour: for a four-element array the iterator must take exactly four unit steps from begin to end, making this a test of the iterator's increment semantics. TC-03 tests the associativity property, which is relevant because `std::accumulate` performs a strictly left-to-right fold — confirming associativity ensures the result would be identical even if a parallel-reduce strategy were used. TC-04 checks the Scenario 3 label. TC-05 verifies the `const` binding of the result. TC-06 confirms all five scenarios are numerically consistent.

## Overview
Demonstrates Scenario 3 of the Iterator pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-3.cpp`
- **Pattern:** Iterator
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value 0
- **Then:** The computed total equals 5

### TC-02: Array iterator advances one position per element
- **Given:** A four-element array
- **When:** The iterator is advanced from begin() to end()
- **Then:** Exactly four increments occur, touching each element exactly once

### TC-03: Lambda cost-addition is associative with integer addition
- **Given:** Costs summed in any grouping
- **When:** The sums are compared to the canonical left-to-right accumulate result
- **Then:** All groupings yield 5, confirming addition associativity

### TC-04: Printed output contains the Scenario 3 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Iterator Pattern | Scenario 3 | total=5`

### TC-05: The const int total is initialized once from the accumulate result
- **Given:** `const int total = std::accumulate(...)`
- **When:** The initializer is evaluated
- **Then:** `total` is bound to 5 and remains so for the rest of `main()`

### TC-06: Scenario 3 output is identical in total value to Scenarios 1, 2, 4, 5
- **Given:** All five example files for iterator-pattern use the same flow array
- **When:** Each is run
- **Then:** All print `total=5`

## Edge Cases
- An array with alternating positive and negative costs (e.g., {1,-1,1,-1}) gives total=0
- The maximum array size supported by `std::array` on this platform exceeds 4; no issues arise
- `flow.end() - flow.begin()` equals 4, the element count

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Iterator Pattern | Scenario 3 | total=5\n`
- Program exits with return code 0
