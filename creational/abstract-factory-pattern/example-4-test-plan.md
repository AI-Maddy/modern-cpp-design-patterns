# Test Plan: example-4.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
Scenario 4 demonstrates the Abstract Factory concept by producing four `Step` products — each an aggregate with a single `cost` field — from a `constexpr` array that acts as the concrete factory's fixed product catalogue. The `std::accumulate` call with a summing lambda acts as the client that consumes the factory's products and reduces them to a total, while the "Scenario 4" label in stdout identifies this concrete factory variant among the five in the series.

### What to Test & How
- Baseline accumulation: accumulate `{1, 1, 2, 1}` from `0` and assert total is `5`.
- Output label: capture stdout and confirm the string is exactly `Abstract Factory Pattern | Scenario 4 | total=5`.
- Aggregate initialisation: construct `Step{2}` and read `s.cost` to confirm brace initialisation sets the `cost` field correctly.
- Seed propagation: call `std::accumulate` with initial value `10` over costs `{1, 1, 2, 1}` and assert total is `15`, verifying the seed is added rather than ignored.
- High-cost boundary: supply one `Step{INT_MAX / 4}` and three `Step{0}` values and assert no overflow occurs and the total equals `INT_MAX / 4`.
- Scenario label uniqueness: run all five example programs and confirm only Scenario 4's output contains the substring `Scenario 4`.

### How the Test Cases Were Developed
TC-01 and TC-02 are derived from the literal `main` body and establish the minimum correctness bar. TC-03 is a unit-level check of the `Step` aggregate struct itself, confirming brace initialisation maps the first argument to `cost` — a prerequisite for all other test cases. TC-04 tests the seed-propagation property of `std::accumulate` specifically with a non-zero initial value, which is a branch of behaviour not exercised by the default `0` seed. TC-05 probes the overflow boundary using a value that is safe for four elements, validating the upper limit without triggering undefined behaviour. TC-06 was added to enforce that the "Scenario 4" label string is unique across all five examples.

## Overview
Demonstrates the Abstract Factory pattern (Scenario 4) by accumulating the integer `cost` fields of a fixed four-element array of `Step` structs and printing the resulting total. Structurally identical to other scenario examples, distinguished by the "Scenario 4" label in its output.

## Unit Under Test
- **File:** `example-4.cpp`
- **Pattern:** Abstract Factory
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Correct total for the default four-step flow
- **Given:** A `constexpr` array of four `Step` values with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with an initial sum of `0`
- **Then:** The returned total equals `5`

### TC-02: Output line matches expected format for Scenario 4
- **Given:** The program is executed without modification
- **When:** `main` runs to completion
- **Then:** Stdout is `Abstract Factory Pattern | Scenario 4 | total=5`

### TC-03: Lambda correctly handles a step with maximum single positive cost
- **Given:** A single `Step{cost = INT_MAX / 4}` and three `Step{cost=0}`
- **When:** `std::accumulate` runs
- **Then:** Total equals `INT_MAX / 4` (no overflow)

### TC-04: Accumulator initial value propagates correctly
- **Given:** `std::accumulate` is called with initial value `10` instead of `0` over costs `{1,1,2,1}`
- **When:** The accumulation completes
- **Then:** Total equals `15`

### TC-05: Scenario 4 output is distinct from Scenario 1–3 and Scenario 5
- **Given:** All five example programs are compiled and run
- **When:** Their stdout labels are compared
- **Then:** Each produces a unique "Scenario N" label; Scenario 4 output contains `Scenario 4`

### TC-06: `Step` struct is an aggregate — brace initialization with cost field
- **Given:** `Step{2}` is constructed
- **When:** Its `cost` member is read
- **Then:** `cost` equals `2`

## Edge Cases
- Array where all costs are zero — total must be `0`
- Array containing exactly one element — minimal non-empty range
- Costs summing to a negative number — verify signed int accumulation
- `constexpr` evaluation at compile time — total could be verified as a `constexpr` value
- Larger array sizes — `std::accumulate` must scale linearly

## Expected Outputs / Assertions
- Program exits with return code `0`
- Stdout contains exactly: `Abstract Factory Pattern | Scenario 4 | total=5`
- `total` equals `5` for the default `{1, 1, 2, 1}` input
