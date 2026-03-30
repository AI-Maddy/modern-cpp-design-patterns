# Test Plan: example-2.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
Scenario 2 uses the same Factory Method product-accumulation idiom as Scenario 1 — a four-element `Step` array whose `cost` fields are summed by `std::accumulate` — but labels its output "Scenario 2" to represent a distinct concrete factory variant. The structural identity between the two scenarios reinforces the Factory Method principle that different factories can produce the same product type (`Step`) while remaining distinguishable by a contextual identifier (the scenario label).

### What to Test & How
- Accumulation result: assert `std::accumulate` over `{1, 1, 2, 1}` with seed `0` returns `5`.
- Scenario 2 label: capture stdout and confirm it contains `Scenario 2` and does not contain `Scenario 1`.
- Lambda with zero-cost step: call the lambda with running sum `4` and `Step{0}` and assert the output is `4`.
- Two-step partial accumulation: supply `{Step{1}, Step{1}, Step{2}}` (first three) and assert partial total is `4`.
- Cross-scenario output comparison: run Scenario 1 and Scenario 2 and assert outputs differ only in the scenario digit.
- Exit code: assert the process exits with code `0`.

### How the Test Cases Were Developed
TC-01 and TC-02 are derived from the program's `main` — one for numeric correctness, one for formatted output. TC-03 probes the lambda with a zero-cost step to confirm the lambda is a pure addition — a `sum + s.cost` formulation rather than a multiplicative one. TC-04 computes a partial accumulation over the first three elements to verify that the left-to-right fold produces the expected running total at each step. TC-05 compares outputs from Scenario 1 and Scenario 2 to enforce the design constraint that they are identical except for the scenario digit. TC-06 checks process exit status as an integration-level assertion.

## Overview
Demonstrates the Factory Method pattern (Scenario 2) by summing `Step` costs in a four-element array and printing the labeled total. Structurally identical to Scenario 1, distinguished by the "Scenario 2" output label.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** Factory Method
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Default input produces total of 5
- **Given:** Array `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` with initial `0` runs
- **Then:** `total` equals `5`

### TC-02: Output is labelled "Scenario 2"
- **Given:** Unmodified program
- **When:** `main` completes
- **Then:** Stdout is `Factory Method Pattern | Scenario 2 | total=5`

### TC-03: Lambda handles step with cost 0 correctly
- **Given:** Running sum of `4` and `Step{cost=0}`
- **When:** Lambda is applied
- **Then:** Return value is `4` (unchanged)

### TC-04: Scenario 2 output differs from Scenario 1 only in the scenario digit
- **Given:** Both scenario programs run
- **When:** Output strings are compared
- **Then:** Only the scenario number digit differs; `total=5` is identical

### TC-05: Sum of two highest-cost steps equals 3
- **Given:** Steps `{1, 1, 2, 1}` — top two costs are `2` and `1`
- **When:** Only those two are accumulated
- **Then:** Partial sum is `3`

### TC-06: Process exits with code 0
- **Given:** Normal execution
- **When:** `main` returns
- **Then:** Exit code `0` is observed

## Edge Cases
- All costs are zero — total is `0`
- Single element — `std::accumulate` on a one-element range
- Negative costs — algebraic sum is correct
- Non-default initial value (e.g., `100`) — result is `100 + sum(costs)`
- `constexpr` evaluation — the array can be verified at compile time

## Expected Outputs / Assertions
- Program exits with return code `0`
- Stdout contains exactly: `Factory Method Pattern | Scenario 2 | total=5`
- `total` equals `5` for the default input
