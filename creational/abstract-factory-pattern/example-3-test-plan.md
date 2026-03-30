# Test Plan: example-3.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
Scenario 3 applies the Abstract Factory concept to a `constexpr` array of four `Step` products, each carrying a `cost` field set at construction time via aggregate initialisation. The client code uses `std::accumulate` with a stateless summing lambda to fold the product family into a single total, and the "Scenario 3" label in the output string identifies which factory variant produced the result — a pattern-level distinction that mirrors how an abstract factory identifies which concrete family it belongs to.

### What to Test & How
- Total correctness: accumulate costs `{1, 1, 2, 1}` from `0` and assert total is `5`.
- Ordered partial sums: confirm the lambda produces running totals `1, 2, 4, 5` as it processes each element left-to-right.
- All-equal costs: supply four `Step{2}` values and assert total is `8`, verifying linear scaling.
- Output label: capture stdout and assert the exact string `Abstract Factory Pattern | Scenario 3 | total=5`, with `Scenario 3` present and no other scenario number.
- Exit code: verify the process exits with code `0`.
- Empty array boundary: confirm `std::accumulate` over a zero-element range returns the initial value `0`.

### How the Test Cases Were Developed
TC-01 and TC-02 are direct projections of the program's own `main` logic and serve as the primary pass/fail indicators. TC-03 was developed to validate left-to-right accumulation order by observing intermediate partial sums — this distinguishes `std::accumulate` semantics from an unordered reduction. TC-04 verifies scaling behaviour with uniform costs, which catches off-by-one errors in loop bounds. TC-05 checks label identity to ensure this scenario's output string is not mistakenly sharing text with an adjacent scenario. TC-06 covers the zero-element edge case, which is the neutral-element property of `std::accumulate`.

## Overview
Demonstrates the Abstract Factory pattern (Scenario 3) by accumulating the integer `cost` fields of a fixed four-element array of `Step` structs and printing the resulting total. The code structure is the same as the other scenario examples, differentiated only by the scenario label in output.

## Unit Under Test
- **File:** `example-3.cpp`
- **Pattern:** Abstract Factory
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Correct total for the default four-step flow
- **Given:** A `constexpr` array of four `Step` values with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with an initial value of `0`
- **Then:** The returned total equals `5`

### TC-02: Output line matches expected format exactly
- **Given:** The program is executed without modification
- **When:** `main` runs to completion
- **Then:** Stdout is `Abstract Factory Pattern | Scenario 3 | total=5`

### TC-03: Lambda produces partial sums in correct order
- **Given:** Steps `{1, 1, 2, 1}` processed left-to-right
- **When:** The accumulator lambda is applied at each step
- **Then:** Partial sums are `1`, `2`, `4`, `5` in order

### TC-04: Flow with all identical costs sums correctly
- **Given:** Four `Step` values each with `cost = 2`
- **When:** `std::accumulate` runs
- **Then:** Total equals `8`

### TC-05: Output label is "Scenario 3" (not 1, 2, 4, or 5)
- **Given:** The unmodified program
- **When:** Output is captured
- **Then:** The string `Scenario 3` appears in stdout and no other scenario number appears

### TC-06: Return value of main is zero (clean exit)
- **Given:** The program executes normally
- **When:** The process exits
- **Then:** Exit code is `0`

## Edge Cases
- All costs equal to zero — total must be `0`, label still present
- Single-element array — verifies `std::accumulate` handles size-1 range
- Negative cost in one `Step` — result should be algebraically correct
- Overflow scenario with large `int` costs — accumulation may overflow; behavior is implementation-defined
- Empty array (size 0) — `std::accumulate` returns initial value `0`

## Expected Outputs / Assertions
- Program exits with return code `0`
- Stdout contains exactly: `Abstract Factory Pattern | Scenario 3 | total=5`
- `total` evaluates to `5` for the `{1, 1, 2, 1}` input array
