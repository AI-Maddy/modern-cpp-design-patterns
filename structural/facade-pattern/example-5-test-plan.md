# Test Plan: example-5.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This final Facade scenario confirms the type contract of the facade's output: `std::accumulate` with an `int` initial value returns an `int`, and `total` is stored and printed as an `int`. The facade's type-inference rules mean the result type matches the initial-value type — a subtle but important contract that this scenario makes explicit. The Facade's simplified interface returns exactly what the client needs without the client managing type casting.

### What to Test & How
- Verify `total == 5` for `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial `0`.
- Verify stdout contains `"Facade Pattern | Scenario 5 | total=5"` (stdout capture).
- Verify `"Scenario 5"` is the last in the facade series — no higher-numbered scenario file exists.
- Verify the facade returns an `int` (the same type as the initial value `0`), with no implicit narrowing on output.
- Verify exactly one newline terminates the output line — `main` has a single `std::cout` call.
- Testing approach: stdout capture; type inspection confirming `total` is `int`; single-line output assertion.

### How the Test Cases Were Developed
TC-01 confirms the facade total. TC-02 validates the Scenario 5 label. TC-03 establishes that this is the series-final scenario, ruling out any off-by-one in scenario numbering. TC-04 makes the facade's type-inference contract testable: using `0` as initial value means `total` is `int`, and printing it with `<<` would silently fail (or compile differently) if the type were wrong. TC-05 verifies single-line output, derived from the observation that `main` has exactly one `std::cout` call and a `"\n"` terminator. TC-06 closes with the exit-code check.

## Overview
Demonstrates the Facade Pattern (Scenario 5) by providing a simplified accumulation interface over `Step` objects and printing the aggregated total.

## Unit Under Test
- **File:** `example-5.cpp`
- **Pattern:** Facade
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct summation of four Step costs
- **Given:** `constexpr std::array<Step, 4> flow{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` runs with initial `0`
- **Then:** `total` equals `5`

### TC-02: Output line is labeled Scenario 5
- **Given:** `total=5`
- **When:** `std::cout` runs
- **Then:** Stdout contains `"Facade Pattern | Scenario 5 | total=5"`

### TC-03: Scenario 5 is the last in the facade series
- **Given:** Scenarios 1–5 exist in the facade directory
- **When:** Scenario 5 executable runs
- **Then:** Its label `"Scenario 5"` is numerically highest in the series

### TC-04: `std::accumulate` returns `int` matching the type of initial value
- **Given:** Initial value is `0` (an `int`)
- **When:** `std::accumulate` infers the result type
- **Then:** `total` is of type `int`; printing it with `<<` works correctly

### TC-05: One newline terminates the output line
- **Given:** `std::cout << ... << "\n"`
- **When:** Output is captured
- **Then:** The output line is terminated by exactly one newline character

### TC-06: Program exits normally with code 0
- **Given:** Normal execution
- **When:** `main` returns `0`
- **Then:** Exit code is `0`

## Edge Cases
- Replacing the `"\n"` with `std::endl` would also flush the stream; both produce identical visible output.
- A `constexpr` computed total would allow compile-time validation.
- Calling the program with `STDOUT` redirected to a file would still produce the correct output.

## Expected Outputs / Assertions
- Stdout line: `"Facade Pattern | Scenario 5 | total=5"`
- `total == 5`
- Return value of `main` is `0`
