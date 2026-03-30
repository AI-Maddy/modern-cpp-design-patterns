# Test Plan: example-2.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
Scenario 2 demonstrates the Prototype pattern with a `constexpr` array of four `Step` products, each of which can be value-copied to produce a fresh prototype. The `std::accumulate` lambda client consumes the step products and sums their `cost` fields. The "Scenario 2" label distinguishes this concrete prototype variant, while the copy semantics of `Step` — confirmed by the fact that copying does not share state with the original — are the core Prototype behaviour under test.

### What to Test & How
- Accumulation total: assert `std::accumulate` over `{1, 1, 2, 1}` from seed `0` returns `5`.
- Scenario 2 label: capture stdout and confirm the output is exactly `Prototype Pattern | Scenario 2 | total=5`.
- Copy semantics fidelity: copy `Step{5}` and assert the copy's `cost` is `5`.
- Clone independence: modify the copy's `cost` and assert the source's `cost` is unchanged.
- Lambda side-effect freedom: call the lambda twice with the same arguments and assert both calls return the same value without mutating `s`.
- Two-step accumulation: accumulate `{Step{3}, Step{4}}` and assert total is `7`.

### How the Test Cases Were Developed
TC-01 and TC-02 are taken from the `main` function's computation and output, forming the primary regression tests. TC-03 and TC-04 directly test the two Prototype properties — fidelity and independence — using a standalone `Step` copy rather than the full array, isolating the copy-semantics behaviour from the accumulation logic. TC-05 tests lambda purity (reading `s.cost` without writing `s`) because a lambda that modifies `s` would violate the `const Step&` contract and could corrupt prototype instances. TC-06 uses a two-element accumulation as a minimal multi-step case that validates the lambda chaining without requiring the full four-step context.

## Overview
Demonstrates the Prototype pattern (Scenario 2) by summing the `cost` fields of a four-element `Step` array and printing the labeled total. The "Scenario 2" label distinguishes this example within the prototype pattern series.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** Prototype
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Default input yields total of 5
- **Given:** `constexpr` array `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` with initial `0`
- **Then:** `total` equals `5`

### TC-02: Output is labelled "Scenario 2"
- **Given:** Unmodified program
- **When:** `main` runs to completion
- **Then:** Stdout is `Prototype Pattern | Scenario 2 | total=5`

### TC-03: Step struct supports value copy semantics
- **Given:** `Step{cost=5}` as source
- **When:** Copied to another `Step` variable
- **Then:** The copy has `cost == 5` and changes to the copy do not affect the source

### TC-04: Lambda accumulator is side-effect-free
- **Given:** Same sum and `Step` inputs
- **When:** Lambda is called multiple times
- **Then:** Same return value each time; no mutation of captured variables

### TC-05: Two-step array produces sum equal to both costs added
- **Given:** Array `{Step{3}, Step{4}}`
- **When:** `std::accumulate` runs
- **Then:** Total equals `7`

### TC-06: Process exits with code 0
- **Given:** Normal program execution
- **When:** `main` returns
- **Then:** Exit code is `0`

## Edge Cases
- All zero costs — total is `0`; output line still produced
- Single-element array — minimum non-empty range
- Negative step cost — algebraic correctness required
- Very large positive cost risking overflow — document as known risk
- `constexpr` array — can be validated at compile time

## Expected Outputs / Assertions
- Program exits with return code `0`
- Stdout contains exactly: `Prototype Pattern | Scenario 2 | total=5`
- `total` equals `5` for the `{1, 1, 2, 1}` input
