# Test Plan: example-2

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 2 file demonstrates the State pattern with a focus on parameter semantics: the lambda's `int sum` parameter is passed by value (the running state total, copied at each step) and the `const Step& s` parameter is a reference to the current state (read-only, no copy) — together these ensure the state-cost accumulation modifies only the local `sum` copy, not any external variable or the state object itself.

### What to Test & How
- Verify the Scenario 2 state traversal of `{1, 1, 2, 1}` produces total=5 — accumulate result comparison.
- Verify Scenario 2 label distinguishes this from Scenario 1 — stdout string check.
- Verify the lambda takes `sum` by value and `s` by const reference — no external mutation occurs.
- Verify stdout contains "State Pattern | Scenario 2 | total=5" — stdout capture.
- Verify the lambda's return type is `int` matching the initial value type — `const int total` assignment is type-correct.
- Verify an alternative state array `{0, 0, 5, 0}` (single non-zero state) also produces total=5.

### How the Test Cases Were Developed
TC-01 is the canonical state traversal result. TC-02 checks the Scenario 2 label. TC-03 specifically tests the by-value/by-reference parameter semantics, which is the defining characteristic of this scenario and is critical for correctness — a by-reference `sum` would make the lambda mutate the accumulator externally. TC-04 validates the full output format. TC-05 tests the return-type correctness of the lambda to confirm `std::accumulate` can assign its return value to `const int total`. TC-06 uses a single-active-state array `{0, 0, 5, 0}` to verify the accumulation correctly handles a state with a unique non-zero cost.

## Overview
Demonstrates Scenario 2 of the State pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** State
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value 0
- **Then:** The computed total equals 5

### TC-02: Scenario 2 label distinguishes this file from example-1
- **Given:** The program runs
- **When:** stdout is captured
- **Then:** The output line contains "Scenario 2"

### TC-03: Lambda takes `int sum` by value and `const Step& s` by reference
- **Given:** Lambda signature `[](int sum, const Step& s) { return sum + s.cost; }`
- **When:** Called
- **Then:** `sum` is a local copy; `s` is a reference; neither the array nor the original accumulator is mutated

### TC-04: Printed output contains the Scenario 2 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `State Pattern | Scenario 2 | total=5`

### TC-05: `std::accumulate` returns `int` matching the initial value's type
- **Given:** Initial value is `0` (int)
- **When:** Accumulate returns
- **Then:** The return type is `int`; assignment to `const int total` is valid

### TC-06: Changing costs to `{0, 0, 5, 0}` gives the same total of 5
- **Given:** Hypothetical array with only one non-zero element
- **When:** Accumulate runs
- **Then:** Total equals 5, confirming the third element alone can match the canonical total

## Edge Cases
- A mix of positive and negative costs that cancel out gives total=0
- All costs being equal (e.g., all 1s) makes the total equal to the array size
- A two-element array with costs `{2, 3}` produces total=5

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `State Pattern | Scenario 2 | total=5\n`
- Program exits with return code 0
