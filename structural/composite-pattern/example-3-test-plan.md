# Test Plan: example-3.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example illustrates the Composite pattern by emphasizing that the `Step{2}` leaf at index 2 is the single non-unit child in the composite `flow` array, and its removal or change would alter the composite total. The uniform `std::accumulate` + lambda traversal does not distinguish between heavy and light leaves — the Composite pattern's uniformity means the same code path handles `Step{1}` and `Step{2}` identically, with each leaf contributing its own `cost` value to the parent total.

### What to Test & How
- Verify `total == 5` for `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial `0`.
- Verify stdout contains `"Composite Pattern | Scenario 3 | total=5"` (stdout capture).
- Verify that removing `Step{2}` and replacing it with `Step{1}` would yield `total=4` — confirming the non-unit leaf's contribution is correctly counted.
- Verify the `"Scenario 3"` label uniquely identifies this output among the five composite examples.
- Verify no heap allocation: `flow` is `constexpr std::array`, and the composite traversal uses no dynamic memory.
- Testing approach: stdout capture; boundary reasoning about removing the `Step{2}` leaf; `constexpr` inspection for static verification.

### How the Test Cases Were Developed
TC-01 confirms the ground-truth total. TC-02 validates the Scenario 3 label. TC-03 isolates the `Step{2}` leaf as the single non-unit composite child, establishing a boundary case: any bug that undercounts `Step{2}` as `Step{1}` would produce `total=4` rather than `5`. TC-04 addresses output-label uniqueness within the five-scenario series. TC-05 adds the no-heap-allocation property, derived from the `constexpr std::array` declaration. TC-06 provides the exit-code check.

## Overview
Demonstrates the Composite Pattern (Scenario 3) by aggregating the `cost` field of a four-element `Step` array via `std::accumulate` and printing the total.

## Unit Under Test
- **File:** `example-3.cpp`
- **Pattern:** Composite
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct summation of four Step costs
- **Given:** `constexpr std::array<Step, 4> flow{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` processes the range
- **Then:** `total` equals `5`

### TC-02: Output line is labeled Scenario 3
- **Given:** `total=5`
- **When:** `std::cout` runs
- **Then:** Stdout contains `"Composite Pattern | Scenario 3 | total=5"`

### TC-03: Step{2} at index 2 is the only non-unit element
- **Given:** Costs are `{1,1,2,1}`
- **When:** Accumulated
- **Then:** The contribution of the second element differs from the others; removing it would give `total=4`

### TC-04: Output label distinguishes from Scenarios 1 and 2
- **Given:** Scenarios 1–5 share identical computation
- **When:** Scenario 3 runs
- **Then:** The string `"Scenario 3"` uniquely marks this output

### TC-05: No dynamic memory allocation
- **Given:** `flow` is a `constexpr std::array` (no heap use)
- **When:** The program executes
- **Then:** No `new`, `malloc`, or equivalent is called

### TC-06: Program exits normally
- **Given:** All operations complete
- **When:** `main` returns `0`
- **Then:** Exit code is `0`

## Edge Cases
- Inserting a `Step{-1}` would reduce the total below `5`.
- A repeated `Step{2}` at multiple positions would increase the total.
- The `constexpr` array disallows runtime mutations.

## Expected Outputs / Assertions
- Stdout line: `"Composite Pattern | Scenario 3 | total=5"`
- `total == 5`
- Return value of `main` is `0`
