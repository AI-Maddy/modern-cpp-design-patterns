# Test Plan: example-3.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
Scenario 3 is the midpoint example in the Factory Method series: a `constexpr` array of four `Step` products is folded left-to-right by `std::accumulate` with a stateless lambda to produce the total cost. The "Scenario 3" label in the output identifies this concrete factory variant, and the referential transparency of the lambda — confirmed by the fact that calling it with the same inputs always returns the same value — mirrors the Factory Method principle that a concrete factory's creation logic is deterministic and side-effect-free.

### What to Test & How
- Accumulation total: assert `std::accumulate` over `{1, 1, 2, 1}` from `0` returns `5`.
- Partial three-step accumulation: accumulate the first three elements `{1, 1, 2}` from `0` and assert the result is `4`.
- Lambda referential transparency: call the lambda twice with identical `sum` and `Step` inputs and assert both calls return the same value.
- Mutated high-cost element: replace `flow[2].cost` with `5` and assert the total becomes `8` (delta of `3`).
- Output format: assert stdout matches exactly `Factory Method Pattern | Scenario 3 | total=5`.
- Stderr cleanliness: assert stderr is empty during normal execution.

### How the Test Cases Were Developed
TC-01 and TC-02 are direct projections of the `main` sequence — the numeric result and the output string. TC-03 accumulates only the first three elements to verify that the fourth element (`cost=1`) contributes `1` to the total, isolating each element's contribution. TC-04 specifically tests lambda referential transparency because a stateful or context-dependent lambda would invalidate the Factory Method's promise of repeatable product creation. TC-05 mutates the high-cost element to quantify its exact contribution (`2`) by observing the delta from `5` to `8` when cost changes from `2` to `5`. TC-06 checks stderr cleanliness to confirm no diagnostic output is emitted unintentionally.

## Overview
Demonstrates the Factory Method pattern (Scenario 3) by summing `Step` costs via `std::accumulate` and printing the labeled total. The "Scenario 3" label marks this as the midpoint of the five-scenario Factory Method series.

## Unit Under Test
- **File:** `example-3.cpp`
- **Pattern:** Factory Method
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Correct total for default four-step flow
- **Given:** Array `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` runs with initial sum `0`
- **Then:** `total` equals `5`

### TC-02: Output label is "Scenario 3"
- **Given:** Unmodified program
- **When:** Stdout captured after `main` runs
- **Then:** Output is `Factory Method Pattern | Scenario 3 | total=5`

### TC-03: Partial accumulation through first three steps yields 4
- **Given:** First three steps of costs `{1, 1, 2}`
- **When:** `std::accumulate` over those three elements with initial `0`
- **Then:** Result is `4`

### TC-04: Lambda is referentially transparent
- **Given:** Same `sum` and `Step` inputs passed to the lambda at different times
- **When:** Lambda is evaluated both times
- **Then:** Returns the same value — no side effects

### TC-05: Replacing step at index 2 with cost 5 changes total from 5 to 8
- **Given:** Modified array `{Step{1}, Step{1}, Step{5}, Step{1}}`
- **When:** Accumulation runs
- **Then:** Total is `8`

### TC-06: Program does not write to stderr
- **Given:** Normal execution
- **When:** `main` runs
- **Then:** Stderr is empty; all output goes to stdout

## Edge Cases
- All costs zero — total `0`, output still produced
- Single-element array — boundary for `std::accumulate`
- Array with a negative cost — signed arithmetic is correct
- `constexpr` flow array — mutations at runtime disallowed by compiler
- All costs equal to `INT_MAX / 4` — four elements may cause overflow; document risk

## Expected Outputs / Assertions
- Program exits with return code `0`
- Stdout contains exactly: `Factory Method Pattern | Scenario 3 | total=5`
- `total` equals `5` for the `{1, 1, 2, 1}` input
