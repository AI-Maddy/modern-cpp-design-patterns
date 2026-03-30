# Test Plan: example-2.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example reinforces the Facade concept by verifying the initial-value contract of the `std::accumulate` facade: the facade begins aggregation from `0`, ensuring that the simplified interface correctly initializes its internal state before delegating to the lambda. The client only provides the collection and does not need to know that the accumulator starts at `0` — the facade's API embeds that default as part of its simplified contract.

### What to Test & How
- Verify `total == 5` for `{Step{1}, Step{1}, Step{2}, Step{1}}` through the `std::accumulate` facade with initial `0`.
- Verify stdout emits `"Facade Pattern | Scenario 2 | total=5"` (stdout capture, distinct from Scenario 1).
- Verify the initial value `0` is the facade's start point: the first element `Step{1}` produces running sum `1`, confirming initialization at `0`.
- Verify the Scenario 2 label distinguishes this output from Scenario 1.
- Verify the lambda captures no external state — the facade's simplification is not compromised by hidden dependencies.
- Testing approach: stdout capture; first-step calculation `0 + 1 = 1` as an initialization check; pure-function lambda assertion.

### How the Test Cases Were Developed
TC-01 anchors the total. TC-02 validates the Scenario 2 label. TC-03 focuses on the facade's initial-value boundary: the first element's contribution of `1` can only be produced if the facade correctly starts at `0` rather than any other value. This is a minimal but significant boundary check for the facade's initialization contract. TC-04 confirms output-label uniqueness. TC-05 tests the stateless-lambda property to verify the facade's simplification is clean. TC-06 provides the exit-code check.

## Overview
Demonstrates the Facade Pattern (Scenario 2) by providing a simplified accumulation interface over `Step` objects and printing the aggregated total.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** Facade
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct summation of four Step costs
- **Given:** `constexpr std::array<Step, 4> flow{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` runs
- **Then:** `total` equals `5`

### TC-02: Output line is labeled Scenario 2
- **Given:** `total=5`
- **When:** `std::cout` runs
- **Then:** Stdout contains `"Facade Pattern | Scenario 2 | total=5"`

### TC-03: Accumulate initial value is 0
- **Given:** Third `std::accumulate` argument is `0`
- **When:** First element processed
- **Then:** Running sum starts at `0 + 1 = 1`

### TC-04: Scenario 2 is distinct from Scenario 1
- **Given:** Identical logic in both scenarios
- **When:** Scenario 2 runs
- **Then:** Output label says `"Scenario 2"` not `"Scenario 1"`

### TC-05: Lambda is a pure function
- **Given:** Captures no state
- **When:** Invoked with `(sum, s)`
- **Then:** Returns `sum + s.cost` deterministically

### TC-06: Program exits normally
- **Given:** No errors
- **When:** `main` returns `0`
- **Then:** Exit code is `0`

## Edge Cases
- Negative `cost` values are algebraically correct.
- An empty range would return the initial value `0`.
- `constexpr` guarantees no runtime mutation of the input array.

## Expected Outputs / Assertions
- Stdout line: `"Facade Pattern | Scenario 2 | total=5"`
- `total == 5`
- Return value of `main` is `0`
