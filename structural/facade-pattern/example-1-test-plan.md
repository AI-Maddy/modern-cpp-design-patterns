# Test Plan: example-1.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the Facade pattern by exposing a single call to `std::accumulate` — the facade — that hides the iteration loop, the running-sum variable, and the per-element field extraction from `main`. The client (`main`) simply invokes the facade with the collection and an operation; the traversal complexity (iterators, lambda invocations, intermediate state) is entirely encapsulated behind the `std::accumulate` API, which is the simplified interface the Facade provides.

### What to Test & How
- Verify `total == 5` after the facade call `std::accumulate(flow.begin(), flow.end(), 0, lambda)` over `{Step{1}, Step{1}, Step{2}, Step{1}}`.
- Verify stdout contains `"Facade Pattern | Scenario 1 | total=5"` (stdout capture).
- Verify that `main` does not manage a loop variable — the facade encapsulates all iteration state.
- Verify all four `Step` elements contribute to the total through the facade's unified interface.
- Verify the lambda parameter is `const` — the facade does not allow clients to mutate the underlying data.
- Testing approach: stdout capture; inspection that `main` contains no explicit loop; assertion that all four leaf costs reach the accumulator.

### How the Test Cases Were Developed
TC-01 establishes the facade's output value. TC-02 validates the Scenario 1 output label. TC-03 specifically tests the encapsulation property of the Facade pattern: the caller does not manage iteration — this was derived by reading `main` and confirming no explicit loop variable exists. TC-04 verifies that no element is hidden from the facade, which would produce a total less than `5`. TC-05 confirms the `const`-access contract enforced by the facade's lambda parameter. TC-06 provides the exit-code check.

## Overview
Demonstrates the Facade Pattern (Scenario 1) by providing a simplified interface (`std::accumulate` with a lambda) over a collection of `Step` objects, summing their `cost` fields and printing the total.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Facade
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct summation of four Step costs
- **Given:** `constexpr std::array<Step, 4> flow{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` runs with initial `0`
- **Then:** `total` equals `5`

### TC-02: Output line is labeled Facade Pattern Scenario 1
- **Given:** `total=5`
- **When:** `std::cout` runs
- **Then:** Stdout contains `"Facade Pattern | Scenario 1 | total=5"`

### TC-03: `std::accumulate` acts as the facade call hiding loop logic
- **Given:** The lambda and `std::accumulate` abstract the iteration
- **When:** Called
- **Then:** The caller (main) does not manage a loop variable; the facade handles traversal

### TC-04: All four Steps contribute through the unified facade
- **Given:** Array has 4 elements
- **When:** `std::accumulate` processes them
- **Then:** Each cost is added once; total is `5`

### TC-05: Lambda parameter is const — no mutation through facade
- **Given:** `const Step& s`
- **When:** Lambda executes
- **Then:** No element is modified

### TC-06: Program exits with code 0
- **Given:** Normal execution
- **When:** `main` returns
- **Then:** Exit code is `0`

## Edge Cases
- A larger array would still produce the correct sum; the algorithm scales linearly.
- All-zero `cost` values give `total=0`.
- The `constexpr` array is immutable at runtime.

## Expected Outputs / Assertions
- Stdout line: `"Facade Pattern | Scenario 1 | total=5"`
- `total == 5`
- Return value of `main` is `0`
