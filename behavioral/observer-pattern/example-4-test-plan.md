# Test Plan: example-4

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 4 file demonstrates the Observer pattern with a `constexpr`-evaluated subject array: the four `Step` events are known at compile time via `constexpr std::array<Step, 4>`, meaning the observer can be verified to have a deterministic set of events to observe, and the `constexpr` qualifier guarantees the subject list cannot be altered at runtime.

### What to Test & How
- Verify the compile-time event array `{1, 1, 2, 1}` produces observer total=5 — accumulate result comparison.
- Verify the Scenario 4 label appears in stdout — exact string check.
- Verify the `constexpr` array is compiler-evaluated — no runtime initialisation occurs for the subject events.
- Verify stdout contains "Observer Pattern | Scenario 4 | total=5" — stdout capture.
- Verify partial observation: observing the last two events `{2, 1}` gives sub-total 3.
- Verify cross-scenario consistency — all five Observer examples produce total=5.

### How the Test Cases Were Developed
TC-01 is the observer result from the compile-time event array. TC-02 checks the Scenario 4 label. TC-03 tests the `constexpr` compile-time property of the subject array, which is the defining characteristic of Scenario 4: the subject events are fixed at compile time, making it possible to reason about the observer's total analytically. TC-04 validates the full output format. TC-05 tests partial observation over `{2, 1}` giving 3, which uses the `begin+2` partial range. TC-06 confirms cross-scenario consistency for the five-scenario Observer series.

## Overview
Demonstrates Scenario 4 of the Observer pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-4.cpp`
- **Pattern:** Observer
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value 0
- **Then:** The computed total equals 5

### TC-02: Output label is "Scenario 4"
- **Given:** The program runs
- **When:** stdout is captured
- **Then:** The line contains "Scenario 4"

### TC-03: The `constexpr` specifier ensures the array is evaluated at compile time
- **Given:** `constexpr std::array<Step, 4> flow{...}`
- **When:** Compiled in a C++17/20 environment
- **Then:** The compiler can verify the array values at compile time; no runtime initialization needed

### TC-04: Printed output contains the Scenario 4 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Observer Pattern | Scenario 4 | total=5`

### TC-05: Passing begin+2 to end as the range gives partial total of 3
- **Given:** Sub-range `[flow.begin()+2, flow.end())` covering `{2, 1}`
- **When:** Accumulate runs with initial=0
- **Then:** Result is 3

### TC-06: Scenario 4 result matches Scenarios 1, 2, 3, 5 for this pattern
- **Given:** All five observer example files share identical flow array
- **When:** Each is run
- **Then:** All print `total=5`

## Edge Cases
- The array elements are of type `Step` (struct), not raw int; the lambda extracts the cost field
- An empty range produces the initial value 0
- The accumulate algorithm does not require random-access iterators; forward iterators suffice

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Observer Pattern | Scenario 4 | total=5\n`
- Program exits with return code 0
