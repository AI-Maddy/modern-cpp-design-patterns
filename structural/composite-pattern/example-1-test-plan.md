# Test Plan: example-1.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example illustrates the Composite pattern by treating the `flow` array as a composite structure whose leaf nodes are individual `Step` objects. `std::accumulate` traverses the composite uniformly — each `Step` is accessed through the same `const Step& s` lambda parameter regardless of its `cost` value — and the lambda extracts the leaf-level `cost` contribution to build the composite total. There is no structural distinction between `Step{1}` leaves and the `Step{2}` leaf; the composite interface handles all uniformly.

### What to Test & How
- Verify `total == 5` after `std::accumulate` aggregates all four `Step` leaf nodes from initial `0`.
- Verify stdout contains `"Composite Pattern | Scenario 1 | total=5"` (stdout capture).
- Verify uniform treatment: each `Step` is accessed via the same lambda interface regardless of its `cost` value.
- Verify `Step{2}` is correctly distinguished from `Step{1}` — the composite total `5` reflects `1+1+2+1`, not `1+1+1+1=4`.
- Verify the lambda does not mutate any composite leaf — `const Step&` enforces read-only access.
- Testing approach: stdout capture for output verification; inspect each leaf contribution to confirm uniform `cost` extraction.

### How the Test Cases Were Developed
TC-01 establishes the ground-truth composite total. TC-02 validates the Scenario 1 label in the output. TC-03 specifically tests the uniform-treatment property — the defining characteristic of the Composite pattern — by confirming the lambda applies the same operation to every leaf regardless of value. TC-04 targets the `Step{2}` leaf as the most discriminating input, since any bug that treated it as `Step{1}` would produce `total=4`. TC-05 verifies leaf immutability via `const Step&`. TC-06 closes with the exit-code check.

## Overview
Demonstrates the Composite Pattern (Scenario 1) by aggregating the `cost` field of a four-element `Step` array through `std::accumulate`, modeling the composite pattern's concept of treating individual items and collections uniformly.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Composite
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct summation of four Step costs
- **Given:** `constexpr std::array<Step, 4> flow{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate(flow.begin(), flow.end(), 0, lambda)` runs
- **Then:** `total` equals `5`

### TC-02: Output line is labeled Composite Pattern Scenario 1
- **Given:** `total=5`
- **When:** `std::cout` prints
- **Then:** Stdout contains `"Composite Pattern | Scenario 1 | total=5"`

### TC-03: Uniform treatment — each Step contributes equally via same interface
- **Given:** All `Step` elements are accessed via the same lambda parameter `const Step& s`
- **When:** Each is processed
- **Then:** The `cost` field is accessed uniformly regardless of its value

### TC-04: Step{2} is correctly distinguished from Step{1}
- **Given:** Index 2 holds `Step{2}` while others hold `Step{1}`
- **When:** Accumulated
- **Then:** The total reflects the larger cost: `1+1+2+1=5`, not `1+1+1+1=4`

### TC-05: The accumulate lambda never modifies the array
- **Given:** Lambda takes `const Step&`
- **When:** Executing
- **Then:** `flow` remains `{1,1,2,1}` throughout

### TC-06: Program exits with code 0
- **Given:** No runtime errors occur
- **When:** `main` returns `0`
- **Then:** Exit code is `0`

## Edge Cases
- An all-zero cost array gives `total=0`.
- A one-element array `{Step{5}}` gives `total=5`.
- The `constexpr` declaration prevents any runtime array modification.

## Expected Outputs / Assertions
- Stdout line: `"Composite Pattern | Scenario 1 | total=5"`
- `total == 5`
- Return value of `main` is `0`
