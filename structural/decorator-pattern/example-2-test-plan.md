# Test Plan: example-2.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example reinforces the Decorator concept by focusing on `Step{2}` as a decorated element whose added behavior (contributing `2` to the total) is functionally equivalent to two consecutive `Step{1}` decorations. The lambda decorator adds the same `s.cost` extraction behavior to every `Step` uniformly, and the fact that `Step{2}` and two `Step{1}` values produce the same net contribution confirms that the decorator does not alter the underlying data — it only adds the read-and-accumulate behavior.

### What to Test & How
- Verify `total == 5` after accumulation over `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial `0`.
- Verify stdout emits `"Decorator Pattern | Scenario 2 | total=5"` (stdout capture, distinct from Scenario 1).
- Verify `Step{2}`'s contribution of `2` equals that of two hypothetical `Step{1}` elements, confirming the decorator correctly reads the `cost` field value.
- Verify the `"Scenario 2"` label distinguishes this file from Scenario 1.
- Verify `flow` is unmodified after accumulation — the decorator adds behavior without mutating the decorated `Step` data.
- Testing approach: stdout capture; reasoning that `1+1+2+1=5` matches the scenario output; `constexpr` immutability check.

### How the Test Cases Were Developed
TC-01 provides the baseline correctness assertion. TC-02 validates the Scenario 2 label. TC-03 uses the equivalence `Step{2} == Step{1} + Step{1}` as a boundary-reasoning argument: it tests whether the decorator correctly extracts the `cost` value `2`, which would differ from `1` if there were a field-access bug. TC-04 validates output-label uniqueness within the decorator scenario series. TC-05 confirms immutability. TC-06 closes with the exit-code assertion.

## Overview
Demonstrates the Decorator Pattern (Scenario 2) by layering cost accumulation over a sequence of `Step` items using `std::accumulate`.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** Decorator
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct summation of four Step costs
- **Given:** `constexpr std::array<Step, 4> flow{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` runs
- **Then:** `total` equals `5`

### TC-02: Output line is labeled Scenario 2
- **Given:** `total=5`
- **When:** `std::cout` runs
- **Then:** Stdout contains `"Decorator Pattern | Scenario 2 | total=5"`

### TC-03: Step{2} doubles the contribution of a single unit-cost step
- **Given:** Costs `{1,1,2,1}`
- **When:** Accumulated
- **Then:** Replacing `Step{2}` with two `Step{1}` elements would yield the same `total=5`

### TC-04: Scenario 2 label is distinct from Scenario 1
- **Given:** Both scenarios share identical data
- **When:** Scenario 2 runs
- **Then:** Output contains `"Scenario 2"` not `"Scenario 1"`

### TC-05: No modifications to `flow` during accumulation
- **Given:** `constexpr` array
- **When:** Lambda runs
- **Then:** Array elements are unchanged

### TC-06: Program exits normally
- **Given:** Clean execution
- **When:** `main` returns `0`
- **Then:** Exit code is `0`

## Edge Cases
- All `Step{0}` would give `total=0`.
- Mixing large and small costs would still be summed correctly.
- Four elements is the fixed minimum iteration count.

## Expected Outputs / Assertions
- Stdout line: `"Decorator Pattern | Scenario 2 | total=5"`
- `total == 5`
- Return value of `main` is `0`
