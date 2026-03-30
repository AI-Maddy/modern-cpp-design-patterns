# Test Plan: example-2

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 2 of the Copy-and-Swap idiom context using an identical `Step`-array accumulation pipeline to Scenario 1, but tagged with a distinct `"Scenario 2"` output label. The `constexpr std::array<Step, 4> flow` is accumulated left-to-right via a stateless lambda, producing a `const int total` that is then written to stdout.

### What to Test & How
- Assert `total == 5` for the canonical cost array `{1, 1, 2, 1}` with initial accumulator `0` (in-process value check).
- Capture stdout and assert the exact string `"Copy And Swap Idiom | Scenario 2 | total=5"` (stdout capture).
- Verify intermediate partial sums `0→1→2→4→5` by tracing the left-to-right accumulation order (sequential state inspection).
- Confirm the `constexpr` array is not mutated: lambda parameter is `const Step&`, so the original elements remain unchanged.
- Verify that the only difference from Scenario 1 is the label — both produce `total=5` from the same data.

### How the Test Cases Were Developed
TC-01 directly reflects the single execution path through `main`. TC-02 was derived from the output format requirement, ensuring the `"Scenario 2"` substring is present and correct. TC-03 tests the operand order in the lambda's addition expression to confirm commutativity does not mask a bug. TC-04 traces intermediate sums to cover the four sequential lambda invocations as separate checkpoints. TC-05 and TC-06 guard against accidental mutation and label duplication with Scenario 1.

## Overview
Demonstrates Scenario 2 of the Copy-and-Swap idiom by accumulating the `cost` fields of four `Step` objects and printing the labeled total to stdout.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** Copy and Swap Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Correct total for the default four-step flow
- **Given:** A constexpr array `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` runs with initial value `0`
- **Then:** `total == 5`

### TC-02: Output label identifies Scenario 2
- **Given:** The program runs to completion
- **When:** The `std::cout` statement executes
- **Then:** stdout contains `"Copy And Swap Idiom | Scenario 2 | total=5"`

### TC-03: Lambda accumulates with correct order of operands
- **Given:** Running sum `sum` and `Step` with `cost = 3`
- **When:** Lambda executes
- **Then:** Returns `sum + 3`; commutative addition gives the same result regardless of order

### TC-04: Accumulation preserves intermediate values
- **Given:** Steps with costs `{1, 1, 2, 1}`
- **When:** Processing step-by-step: `0→1→2→4→5`
- **Then:** Each intermediate partial sum is the correct running total

### TC-05: Constexpr array is not mutated
- **Given:** `constexpr std::array<Step, 4> flow` declared at compile time
- **When:** `std::accumulate` iterates over it
- **Then:** The array remains unchanged (read-only access via const reference in lambda)

### TC-06: Scenario 2 and Scenario 1 produce identical totals
- **Given:** Both example-1.cpp and example-2.cpp use the same `{1,1,2,1}` cost array
- **When:** Both programs run
- **Then:** Both print `total=5`; the only difference is the scenario label

## Edge Cases
- Steps with cost `0`: total remains unchanged relative to sum without those steps
- Large cost values close to `INT_MAX`: risk of integer overflow in accumulation
- Mixed positive and negative costs: result may be less than any individual cost
- Single step array: `total == flow[0].cost`

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Copy And Swap Idiom | Scenario 2 | total=5\n"`
- `main` returns `0`
- `std::accumulate` called with iterators `flow.begin()`, `flow.end()`, and initial value `0`
