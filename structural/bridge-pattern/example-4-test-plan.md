# Test Plan: example-4.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the Bridge pattern by highlighting the single-pass, element-by-element nature of the lambda bridge. Because `std::accumulate` processes each `Step` exactly once and the lambda's `const Step& s` parameter prevents any write-back, the bridge enforces a strict separation of concerns: the traversal abstraction owns iteration and the lambda implementation owns field extraction.

### What to Test & How
- Verify `total == 5` for `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial `0`.
- Verify stdout emits `"Bridge Pattern | Scenario 4 | total=5"` (stdout capture).
- Verify the running-total trace `0 → 1 → 2 → 4 → 5` to confirm each of the four bridge steps contributes the correct delta.
- Verify each element is processed exactly once — `std::accumulate` is a single-pass algorithm and should not revisit elements.
- Verify the `const Step& s` parameter prevents any mutation through the bridge.
- Testing approach: stdout capture; trace-based assertion of partial sums; compiler-enforced read-only check via `const Step&`.

### How the Test Cases Were Developed
TC-01 provides the overall correctness baseline. TC-02 pins the Scenario 4 label. TC-03 traces the running total step-by-step, decomposing the single `total` assertion into four sub-assertions — one per bridge invocation — so a failure at any specific step can be pinpointed. TC-04 isolates the single-pass guarantee, which is a behavioral contract of `std::accumulate` that is worth making explicit. TC-05 formalizes the `const` bridge constraint. TC-06 provides the exit-code check.

## Overview
Demonstrates the Bridge Pattern (Scenario 4) by summing the `cost` field of a fixed four-element `Step` array via `std::accumulate` and printing the result to stdout.

## Unit Under Test
- **File:** `example-4.cpp`
- **Pattern:** Bridge
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct summation of four Step costs
- **Given:** `constexpr std::array<Step, 4> flow{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` processes the full range
- **Then:** `total` equals `5`

### TC-02: Output line is labeled Scenario 4
- **Given:** `total=5`
- **When:** `std::cout` outputs the result
- **Then:** Stdout contains `"Bridge Pattern | Scenario 4 | total=5"`

### TC-03: Running total after each element is correct
- **Given:** Elements are processed in array order
- **When:** Partial sums are traced
- **Then:** They are `0 → 1 → 2 → 4 → 5`

### TC-04: No element is processed more than once
- **Given:** `std::accumulate` is a single-pass algorithm
- **When:** It runs over the four-element range
- **Then:** Each element's `cost` is added exactly once

### TC-05: The `const Step&` parameter prevents accidental mutation
- **Given:** The lambda parameter is `const Step& s`
- **When:** The lambda body executes
- **Then:** The compiler rejects any write to `s.cost`

### TC-06: Process exit code is 0
- **Given:** Normal execution completes
- **When:** `main` returns `0`
- **Then:** The OS receives exit code `0`

## Edge Cases
- An array element with a very large `cost` could overflow `int`; the current inputs are safe.
- If `flow` had zero elements, `total` would equal the initial value `0`.
- Changing the initial accumulator value from `0` to `N` would offset the result by `N`.

## Expected Outputs / Assertions
- Stdout line: `"Bridge Pattern | Scenario 4 | total=5"`
- `total == 5`
- Return value of `main` is `0`
