# Test Plan: example-5

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 5 of the Copy-and-Swap idiom context using the same `Step`-cost accumulation pattern as Scenarios 1–4. A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}` is reduced by `std::accumulate` with a stateless lambda, storing the result in `const int total` and printing it with a `"Scenario 5"` label — the final entry in this five-scenario family.

### What to Test & How
- Assert `total == 5` for `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial value `0` (in-process value check).
- Capture stdout and assert the exact string `"Copy And Swap Idiom | Scenario 5 | total=5"` (stdout capture).
- Verify the first element's boundary contribution: running total after step 0 is `0 + 1 = 1` (first-element boundary check).
- Verify the last element's boundary contribution: running total goes from `4` to `5` after the final step (last-element boundary check).
- Confirm no heap allocation occurs: all data is `constexpr` stack-resident, so Valgrind reports zero heap events.

### How the Test Cases Were Developed
TC-01 is the primary correctness case for the fixed data. TC-02 validates the `"Scenario 5"` label distinguishing this file from its siblings. TC-03 tests the `const int total` single-assignment property to confirm no post-computation mutation is possible. TC-05 and TC-06 were chosen as boundary cases specifically targeting the first and last array elements — these are the two positions `std::accumulate` processes at the limits of the `[begin, end)` range and are most likely to reveal off-by-one errors.

## Overview
Demonstrates Scenario 5 of the Copy-and-Swap idiom using a fixed four-element `Step` array accumulated via `std::accumulate`, printing the labeled sum to stdout.

## Unit Under Test
- **File:** `example-5.cpp`
- **Pattern:** Copy and Swap Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Accumulation of {1,1,2,1} produces 5
- **Given:** `constexpr std::array<Step, 4> flow{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate(flow.begin(), flow.end(), 0, lambda)` is called
- **Then:** Returns `5`

### TC-02: Output label matches Scenario 5
- **Given:** Program runs to completion
- **When:** `std::cout` statement executes
- **Then:** stdout is `"Copy And Swap Idiom | Scenario 5 | total=5\n"`

### TC-03: `const int total` is initialised exactly once
- **Given:** `const int total = std::accumulate(...)`
- **When:** Code executes
- **Then:** `total` is assigned once; subsequent reads return the same value `5`

### TC-04: No heap allocation occurs in this file
- **Given:** Only stack-allocated constexpr arrays and a const int
- **When:** Program runs
- **Then:** No dynamic memory allocation; no potential memory leaks

### TC-05: Boundary — first element contributes to sum
- **Given:** `flow[0].cost == 1`
- **When:** First iteration of accumulation
- **Then:** Running total goes from `0` to `1`

### TC-06: Boundary — last element contributes to sum
- **Given:** `flow[3].cost == 1`
- **When:** Final iteration of accumulation
- **Then:** Running total goes from `4` to `5`

## Edge Cases
- Replacing the largest element `Step{2}` with `Step{0}`: total drops to `3`
- Large arrays: `std::accumulate` is linear; correctness does not depend on array size
- `Step::cost` being `0` for all elements: total is `0`
- Running the program in a loop: identical output on each invocation

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Copy And Swap Idiom | Scenario 5 | total=5\n"`
- `main` returns `0`
- Program is side-effect-free beyond writing to stdout
