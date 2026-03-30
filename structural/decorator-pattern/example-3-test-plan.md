# Test Plan: example-3.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the Decorator pattern at a step-level granularity by making explicit that the running total after processing the first three decorated elements — `Step{1}`, `Step{1}`, `Step{2}` — is `4`, and only after the final decorator application (`Step{1}`) does the total reach `5`. Each lambda invocation is a discrete decoration step that enriches the running sum, and the partial totals (`4` at step 3, `5` at step 4) are directly verifiable test points.

### What to Test & How
- Verify `total == 5` after four decorator applications over `{Step{1}, Step{1}, Step{2}, Step{1}}`.
- Verify stdout contains `"Decorator Pattern | Scenario 3 | total=5"` (stdout capture).
- Verify the lambda is invoked exactly 4 times — once per `Step` decoration — matching the array size.
- Verify the partial sum after the first three decorations is `4` (costs `1+1+2`).
- Verify the final decorator application (`Step{1}` at index 3) raises the total from `4` to `5`.
- Testing approach: stdout capture; step-level partial sum tracing by unit-testing the lambda with `(4, Step{1}) → 5` as the terminal call.

### How the Test Cases Were Developed
TC-01 anchors the final decorated total. TC-02 validates the Scenario 3 label. TC-03 tests invocation count to ensure no step is skipped or double-decorated. TC-04 and TC-05 decompose the final decorator application into two adjacent checkpoints — partial sum `4` before the last step and `5` after — making the last decoration the most finely tested boundary. This boundary was chosen because it is the last chance for an off-by-one bug (e.g., stopping accumulation one element early) to be caught. TC-06 provides the exit-code check.

## Overview
Demonstrates the Decorator Pattern (Scenario 3) by layering cost accumulation over a sequence of `Step` items using `std::accumulate`.

## Unit Under Test
- **File:** `example-3.cpp`
- **Pattern:** Decorator
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct summation of four Step costs
- **Given:** `constexpr std::array<Step, 4> flow{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` processes the full range
- **Then:** `total` equals `5`

### TC-02: Output line is labeled Scenario 3
- **Given:** `total=5`
- **When:** `std::cout` runs
- **Then:** Stdout contains `"Decorator Pattern | Scenario 3 | total=5"`

### TC-03: Lambda invocations match array size
- **Given:** Array contains exactly 4 elements
- **When:** `std::accumulate` iterates
- **Then:** Lambda is invoked exactly 4 times

### TC-04: Partial sum after 3 elements is 4
- **Given:** First three costs are `1,1,2`
- **When:** Partially accumulated through index 2
- **Then:** Running total at that point is `4`

### TC-05: Final element Step{1} increases total from 4 to 5
- **Given:** Running total before index 3 is `4`
- **When:** `Step{1}` at index 3 is processed
- **Then:** Total becomes `5`

### TC-06: Program exits with code 0
- **Given:** No exceptions thrown
- **When:** `main` returns
- **Then:** Exit code is `0`

## Edge Cases
- Changing element order would change intermediate sums but not the final total.
- All-negative `cost` values would produce a negative `total`.
- The program produces identical results on every execution due to `constexpr` inputs.

## Expected Outputs / Assertions
- Stdout line: `"Decorator Pattern | Scenario 3 | total=5"`
- `total == 5`
- Return value of `main` is `0`
