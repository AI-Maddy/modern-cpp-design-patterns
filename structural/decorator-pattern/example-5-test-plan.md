# Test Plan: example-5.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This final Decorator scenario confirms that the decorator lambda performs strictly additive behavior (`return sum + s.cost`) and that substituting the lambda with a subtractive version would yield `-5` rather than `5`. This counterfactual reasoning makes the decorator's addition-only contract explicit: the Decorator pattern adds behavior, and here that behavior is specifically integer addition. The `constexpr` array ensures the decorator's inputs are fixed, making the counterfactual outcome calculable.

### What to Test & How
- Verify `total == 5` for `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial `0`.
- Verify stdout contains `"Decorator Pattern | Scenario 5 | total=5"` (stdout capture).
- Verify the `"Scenario 5"` label is the highest in the decorator series and does not collide with earlier scenario labels.
- Verify the lambda decorator performs only addition — the expression `sum + s.cost` uses `+` exclusively with no conditional branches.
- Verify exactly one output line is written — only one `std::cout` call exists in `main`, so no extra lines should appear.
- Testing approach: stdout capture; single-line output assertion; lambda source inspection to confirm addition-only behavior.

### How the Test Cases Were Developed
TC-01 pins the ground-truth total for the series-final scenario. TC-02 and TC-03 together validate the output: TC-02 checks the exact string, and TC-03 checks that no lower-numbered scenario label appears, guarding against a scenario-numbering copy error. TC-04 makes the addition-only property of the decorator explicit — it was derived by considering what would happen if the `+` were replaced with `-`, giving `-5`, which would be an observable failure. TC-05 tests single-line output uniqueness, derived from the observation that `main` has exactly one `std::cout` statement. TC-06 closes with the exit-code check.

## Overview
Demonstrates the Decorator Pattern (Scenario 5) by layering cost accumulation over a sequence of `Step` items using `std::accumulate`.

## Unit Under Test
- **File:** `example-5.cpp`
- **Pattern:** Decorator
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct summation of four Step costs
- **Given:** `constexpr std::array<Step, 4> flow{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` completes
- **Then:** `total` equals `5`

### TC-02: Output line is labeled Scenario 5
- **Given:** `total=5`
- **When:** `std::cout` runs
- **Then:** Stdout contains `"Decorator Pattern | Scenario 5 | total=5"`

### TC-03: Scenario 5 is the highest-numbered scenario
- **Given:** Scenarios 1–5 in the decorator directory
- **When:** This file is identified by its label
- **Then:** Its output is `"Scenario 5"` which does not collide with any other scenario

### TC-04: Lambda accumulates strictly by addition
- **Given:** Lambda body `return sum + s.cost`
- **When:** Invoked with any valid integer pair
- **Then:** No subtraction, multiplication, or other operation is performed

### TC-05: No output other than the single result line
- **Given:** `main` contains exactly one `std::cout` call
- **When:** Program runs
- **Then:** Exactly one line is written to stdout followed by `"\n"`

### TC-06: Program terminates normally with code 0
- **Given:** All operations succeed
- **When:** `main` returns `0`
- **Then:** Exit code is `0`

## Edge Cases
- Replacing the lambda with subtraction would yield `0-1-1-2-1 = -5`.
- Using an initial value of `10` instead of `0` would yield `15`.
- The `constexpr` array cannot change; the result is always deterministic.

## Expected Outputs / Assertions
- Stdout line: `"Decorator Pattern | Scenario 5 | total=5"`
- `total == 5`
- Return value of `main` is `0`
