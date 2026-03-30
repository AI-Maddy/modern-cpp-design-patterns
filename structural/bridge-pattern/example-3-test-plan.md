# Test Plan: example-3.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example illustrates the Bridge pattern through a specific lambda invocation that is easy to trace in isolation: when the running `sum` reaches `2` and the bridge processes `Step{2}`, the lambda returns `4` — a concrete, single-step verification of the bridge's implementation. The bridge (lambda) is fully decoupled from the traversal (accumulate), so substituting a different lambda would change the result without modifying the abstraction.

### What to Test & How
- Verify `total == 5` for `{Step{1}, Step{1}, Step{2}, Step{1}}` starting from `0`.
- Verify stdout contains `"Bridge Pattern | Scenario 3 | total=5"` (stdout capture).
- Verify the specific bridge invocation `(sum=2, Step{2}) → 4` to isolate the non-unit element's processing.
- Verify that the result is deterministic across runs due to the `constexpr` source array.
- Verify that the output line contains both `"Bridge Pattern"` and `"Scenario 3"` as distinct substrings.
- Testing approach: stdout capture; unit-level lambda invocation with `(2, Step{2})` to produce and assert `4`; property check that the output string contains both required substrings.

### How the Test Cases Were Developed
TC-01 anchors the full-program correctness. TC-02 and TC-05 together validate the output format — TC-02 checks the whole line and TC-05 checks each required substring individually, useful for a streaming-contains assertion. TC-03 was chosen as the most targeted test: the `(sum=2, Step{2})→4` case is the only lambda invocation that involves a non-unit element and a non-unit running sum simultaneously, making it the richest single-step boundary case. TC-04 tests determinism, which is justified by the `constexpr` qualifier on the input.

## Overview
Demonstrates the Bridge Pattern (Scenario 3) by summing the `cost` field of a fixed four-element `Step` array via `std::accumulate` and printing the result to stdout.

## Unit Under Test
- **File:** `example-3.cpp`
- **Pattern:** Bridge
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct summation of four Step costs
- **Given:** `constexpr std::array<Step, 4> flow{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` is called with initial value `0`
- **Then:** `total` equals `5`

### TC-02: Output line is labeled Scenario 3
- **Given:** `total=5`
- **When:** `std::cout` prints
- **Then:** Stdout contains `"Bridge Pattern | Scenario 3 | total=5"`

### TC-03: Lambda correctly processes Step{2}
- **Given:** When the lambda receives `(sum=2, Step{2})`
- **When:** It computes `sum + s.cost`
- **Then:** It returns `4`

### TC-04: Accumulation result is deterministic across runs
- **Given:** The input array is `constexpr` with fixed values
- **When:** The program runs any number of times
- **Then:** `total` is always `5`

### TC-05: Output contains both pattern name and scenario number
- **Given:** The `std::cout` statement includes both `"Bridge Pattern"` and `"Scenario 3"`
- **When:** Output is captured
- **Then:** Both substrings appear in the single output line

### TC-06: Program exits with code 0
- **Given:** No runtime errors
- **When:** `main` returns `0`
- **Then:** Process exit code is `0`

## Edge Cases
- An array of all `Step{0}` would yield `total=0`, not `total=5`.
- Reversing the array order would not change `total` since addition is commutative.
- The four-element fixed size means the loop count is always exactly 4.

## Expected Outputs / Assertions
- Stdout line: `"Bridge Pattern | Scenario 3 | total=5"`
- `total == 5`
- Return value of `main` is `0`
