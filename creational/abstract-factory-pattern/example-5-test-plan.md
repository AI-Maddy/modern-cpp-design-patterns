# Test Plan: example-5.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
Scenario 5, the final example in the Abstract Factory series, constructs a `constexpr` product family of four `Step` values and folds them with `std::accumulate` using a stateless summing lambda. The file's role within the pattern series is to close the five-scenario set: the "Scenario 5" label in its output distinguishes this concrete factory from the others and confirms that every scenario is reachable and independently executable with the same product-family structure.

### What to Test & How
- Accumulation result: assert `std::accumulate` over `{1, 1, 2, 1}` with seed `0` returns `5`.
- Output format: assert stdout matches exactly `Abstract Factory Pattern | Scenario 5 | total=5`.
- Lambda purity: call the lambda with identical inputs twice and assert the return value is the same both times, confirming no captured mutable state.
- Order independence: accumulate costs in forward `{1, 1, 2, 1}` and reversed `{1, 2, 1, 1}` order and assert both totals are `5`.
- Single line output: assert exactly one newline-terminated line is written to stdout and the process exits with code `0`.
- Source array immutability: after `std::accumulate` completes, inspect each `flow[i].cost` and confirm no values were modified.

### How the Test Cases Were Developed
TC-01 and TC-02 are taken directly from the program's `main` function and form the primary regression test. TC-03 was designed to verify lambda purity, which is a prerequisite for correctness in any fold-based computation — a lambda with side effects could produce different results on a second call. TC-04 tests commutativity of integer addition to confirm the accumulation is not order-sensitive, which distinguishes a sum from a non-commutative reduction. TC-05 checks termination and output multiplicity — important for a scenario that is meant to emit exactly one structured line. TC-06 verifies that the `constexpr` source array is unmodified after the fold, checking the const-correctness of the lambda's `const Step&` parameter.

## Overview
Demonstrates the Abstract Factory pattern (Scenario 5) by accumulating the integer `cost` fields of a fixed four-element array of `Step` structs and printing the resulting total. This is the final scenario example, distinguished by the "Scenario 5" label in its output.

## Unit Under Test
- **File:** `example-5.cpp`
- **Pattern:** Abstract Factory
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Correct total for the default four-step flow
- **Given:** A `constexpr` array of four `Step` values with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value `0`
- **Then:** The returned total equals `5`

### TC-02: Output line matches expected format for Scenario 5
- **Given:** The program is executed without modification
- **When:** `main` runs to completion
- **Then:** Stdout is `Abstract Factory Pattern | Scenario 5 | total=5`

### TC-03: Summing lambda is a pure function with no side effects
- **Given:** The lambda `[](int sum, const Step& s){ return sum + s.cost; }` is invoked
- **When:** It is called with the same inputs multiple times
- **Then:** The return value is always identical; no state is mutated outside the lambda

### TC-04: Total is independent of array traversal direction for commutative addition
- **Given:** Costs `{1, 1, 2, 1}` in forward order vs `{1, 2, 1, 1}` in reverse
- **When:** `std::accumulate` runs on both
- **Then:** Both produce total `5`

### TC-05: Scenario 5 is the last scenario — program terminates after single output line
- **Given:** The unmodified program
- **When:** The program runs
- **Then:** Exactly one line is written to stdout and the process exits with code `0`

### TC-06: Cost field of `Step` is the only data member contributing to the total
- **Given:** Two `Step` objects with costs `3` and `4`
- **When:** The lambda accumulates them from `0`
- **Then:** Total is `7`; no other data contributes

## Edge Cases
- All zero costs — total is `0`, label still prints
- Single `Step` in the array — `std::accumulate` returns the single cost
- Costs containing negative integers — signed arithmetic must be correct
- `constexpr` context — verify the array and accumulation can be evaluated at compile time
- Integer boundary: cost values at or near `INT_MIN`/`INT_MAX` — check for undefined overflow behaviour

## Expected Outputs / Assertions
- Program exits with return code `0`
- Stdout contains exactly: `Abstract Factory Pattern | Scenario 5 | total=5`
- `total` equals `5` for the `{1, 1, 2, 1}` input array
