# Test Plan: example-5.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This final Bridge scenario confirms that the lambda bridge performs strictly integer addition (`sum + s.cost`) with no subtraction, branching, or type coercion. Because the `flow` array is `constexpr` and the lambda captures nothing, the Bridge implementation is entirely self-contained and stateless — a clean demonstration that the implementation side of the Bridge can be swapped without affecting the traversal abstraction.

### What to Test & How
- Verify `total == 5` for `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial `0`.
- Verify stdout emits `"Bridge Pattern | Scenario 5 | total=5"` and that it does not contain any earlier scenario number (stdout capture).
- Verify the `"Scenario 5"` label is the numerically last in the bridge series — no `"Scenario 6"` or higher exists.
- Verify the lambda performs only integer addition: the return expression `sum + s.cost` involves no branching or side effects.
- Verify `flow` is unchanged after accumulation — the `constexpr` declaration makes the array read-only at runtime.
- Testing approach: stdout capture; lambda unit-test with the four canonical pairs to confirm addition-only behavior; `constexpr` source means compile-time verifiability.

### How the Test Cases Were Developed
TC-01 grounds the series-final correctness check. TC-02 and TC-03 together validate the output uniqueness: TC-02 checks the exact string, TC-03 asserts numerical ordering — both guard against a scenario-number copy error. TC-04 isolates the addition-only property of the bridge implementation, which distinguishes correct operation from a hypothetical buggy lambda using subtraction or multiplication. TC-05 formalizes the immutability property of the data array. TC-06 confirms clean termination.

## Overview
Demonstrates the Bridge Pattern (Scenario 5) by summing the `cost` field of a fixed four-element `Step` array via `std::accumulate` and printing the result to stdout.

## Unit Under Test
- **File:** `example-5.cpp`
- **Pattern:** Bridge
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct summation of four Step costs
- **Given:** `constexpr std::array<Step, 4> flow{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` is called with initial value `0`
- **Then:** `total` equals `5`

### TC-02: Output line is labeled Scenario 5
- **Given:** `total=5`
- **When:** `std::cout` prints
- **Then:** Stdout contains `"Bridge Pattern | Scenario 5 | total=5"`

### TC-03: Scenario 5 is the last scenario; its label matches
- **Given:** Scenarios 1–5 share identical logic
- **When:** Scenario 5 executable runs
- **Then:** The output uniquely contains `"Scenario 5"` and not `"Scenario 1"` through `"Scenario 4"`

### TC-04: Accumulator lambda performs integer addition only
- **Given:** `sum` is `int` and `s.cost` is `int`
- **When:** The lambda computes `sum + s.cost`
- **Then:** The result is the correct integer sum without truncation for small values

### TC-05: The `flow` array is never modified
- **Given:** `flow` is declared `constexpr`
- **When:** `std::accumulate` reads from it via `const` iterators
- **Then:** `flow` remains unchanged after the call

### TC-06: Program exits normally with code 0
- **Given:** All operations succeed
- **When:** `main` returns `0`
- **Then:** Process exit code is `0`

## Edge Cases
- The total `5` is less than `INT_MAX`, so no overflow risk exists with the current inputs.
- Providing `Step{0}` at any position reduces the total by one compared to `Step{1}`.
- The fixed compile-time array means no dynamic-size or null-pointer edge cases apply.

## Expected Outputs / Assertions
- Stdout line: `"Bridge Pattern | Scenario 5 | total=5"`
- `total == 5`
- Return value of `main` is `0`
