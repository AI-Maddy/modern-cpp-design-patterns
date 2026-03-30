# Test Plan: example-3.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
Scenario 3, the middle example in the Singleton series, accumulates the `cost` fields of a `constexpr` four-element `Step` array through a single `std::accumulate` call and prints the result labelled "Scenario 3". The singleton concept is embodied in the one-and-only accumulation pass: there is no second traversal, no shared mutable state, and the result is uniquely determined by the product catalogue — a deterministic output from a controlled, single-entry computation.

### What to Test & How
- Accumulation total: assert `std::accumulate` over `{1, 1, 2, 1}` from `0` returns `5`.
- Output label: assert stdout matches exactly `Singleton Pattern | Scenario 3 | total=5`.
- First element cost: read `flow[0].cost` and assert it is `1`.
- Modified first element: replace `flow[0]` cost with `10` and assert total is `14`.
- Lambda purity: call the lambda twice with `sum=2` and `Step{3}` and assert both return `5`.
- Single stdout line: assert exactly one newline-terminated line is written.

### How the Test Cases Were Developed
TC-01 and TC-02 are the baseline assertions from the `main` function. TC-03 inspects the first element (`flow[0].cost`) specifically to provide a counterpoint to the often-tested index-2 element, confirming initialisation correctness at the array head. TC-04 mutates the first element to `10` and asserts the total rises to `14`, quantifying that element's contribution precisely. TC-05 calls the lambda twice with identical inputs to verify purity — a lambda that accumulates external state would return different values on repeat invocations. TC-06 checks that the program emits exactly one line, enforcing the singleton's single-output contract.

## Overview
Demonstrates the Singleton pattern (Scenario 3) by accumulating `Step` costs via `std::accumulate` and printing the labeled total. This is the middle scenario of the five-part singleton example series.

## Unit Under Test
- **File:** `example-3.cpp`
- **Pattern:** Singleton
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Default costs sum to 5
- **Given:** `constexpr` array `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` with initial `0` runs
- **Then:** `total` equals `5`

### TC-02: Output label is "Scenario 3"
- **Given:** Unmodified program
- **When:** `main` completes
- **Then:** Stdout is `Singleton Pattern | Scenario 3 | total=5`

### TC-03: First element's cost is 1
- **Given:** Array `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `flow[0].cost` is accessed
- **Then:** Value is `1`

### TC-04: Replacing first element cost with 10 increases total to 14
- **Given:** Array `{Step{10}, Step{1}, Step{2}, Step{1}}`
- **When:** Accumulation runs
- **Then:** Total equals `14`

### TC-05: Lambda is pure and produces same result for identical inputs
- **Given:** Lambda called twice with `sum=2` and `Step{3}`
- **When:** Both calls complete
- **Then:** Both return `5`; no side effects observed

### TC-06: Program produces exactly one line on stdout
- **Given:** Normal execution
- **When:** All stdout output is counted
- **Then:** Exactly one newline-terminated line is written

## Edge Cases
- All costs zero — total is `0`
- Single-element array — size-1 accumulation boundary
- Negative cost — algebraic correctness
- Very large cost values — `int` overflow is undefined behavior
- Summing before vs. after a `constexpr` array modification at compile time

## Expected Outputs / Assertions
- Program exits with return code `0`
- Stdout contains exactly: `Singleton Pattern | Scenario 3 | total=5`
- `total` equals `5` for the `{1, 1, 2, 1}` input
