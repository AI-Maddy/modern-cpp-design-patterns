# Test Plan: example-5.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This final Proxy scenario confirms the type contract of the proxy's output: the lambda returns `sum + s.cost` as `int`, and `std::accumulate` with an `int` initial value propagates that type to `total`. The proxy does not widen, narrow, or transform the type — it faithfully passes the `int` cost value through. Because all inputs are `constexpr`, the proxy's output `5` may be computed at compile time, providing the highest-confidence verification that the proxy forwards values without distortion.

### What to Test & How
- Verify `total == 5` for `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial `int 0`.
- Verify stdout contains `"Proxy Pattern | Scenario 5 | total=5"` (stdout capture).
- Verify `"Scenario 5"` is the last in the proxy series — no higher-numbered scenario exists.
- Verify `total` is type `int` (matching the initial value type) — the proxy preserves the type through the accumulation.
- Verify exactly one newline terminates the output line from the single `std::cout` call.
- Testing approach: stdout capture; type-inference check that initial `0` produces `int total`; single-line output assertion.

### How the Test Cases Were Developed
TC-01 grounds the proxy's output value. TC-02 validates the Scenario 5 label. TC-03 confirms this is the series-final scenario, guarding against off-by-one label errors. TC-04 makes the type-preservation contract explicit: the proxy must not silently convert `int` to a different type — this was derived from the `std::accumulate` type-inference rule that the result type matches the initial value's type. TC-05 tests single-line output uniqueness, derived from reading the single `std::cout` statement in `main`. TC-06 closes with the exit-code assertion.

## Overview
Demonstrates the Proxy Pattern (Scenario 5) by using `std::accumulate` to proxy access to individual `Step::cost` fields and aggregate them into a total.

## Unit Under Test
- **File:** `example-5.cpp`
- **Pattern:** Proxy
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct summation of four Step costs
- **Given:** `constexpr std::array<Step, 4> flow{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` runs with initial `0`
- **Then:** `total` equals `5`

### TC-02: Output line is labeled Scenario 5
- **Given:** `total=5`
- **When:** `std::cout` runs
- **Then:** Stdout contains `"Proxy Pattern | Scenario 5 | total=5"`

### TC-03: Scenario 5 is the final proxy example
- **Given:** Scenarios 1–5 in the proxy directory
- **When:** Scenario 5 runs
- **Then:** The label is `"Scenario 5"`, the last in the series

### TC-04: `std::accumulate` result type matches the initial value type
- **Given:** Initial value is `int 0`
- **When:** Accumulation completes
- **Then:** `total` is of type `int`; no implicit narrowing occurs

### TC-05: Single cout line with newline terminator
- **Given:** `std::cout << ... << "\n"`
- **When:** Output is read
- **Then:** Exactly one newline terminates the single output line

### TC-06: Program terminates normally with code 0
- **Given:** All operations succeed
- **When:** `main` returns `0`
- **Then:** Exit code is `0`

## Edge Cases
- Passing `1` as the initial value to `std::accumulate` would yield `total=6`.
- An array with only `Step{0}` elements gives `total=0`.
- Because all values are `constexpr`, a compiler with constant folding may evaluate `total` at compile time.

## Expected Outputs / Assertions
- Stdout line: `"Proxy Pattern | Scenario 5 | total=5"`
- `total == 5`
- Return value of `main` is `0`
