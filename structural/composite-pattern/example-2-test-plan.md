# Test Plan: example-2.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the Composite pattern by modeling the `flow` array as a parent composite whose four `Step` leaf nodes each contribute their `cost` to the parent total. `std::accumulate` with the lambda provides the uniform traversal: the parent composite aggregates all children through the same `s.cost` access path, irrespective of each child's specific value, embodying the Composite principle that clients treat individual nodes and compositions identically.

### What to Test & How
- Verify `total == 5` for the composite of four leaf nodes `{Step{1}, Step{1}, Step{2}, Step{1}}` starting from `0`.
- Verify stdout emits `"Composite Pattern | Scenario 2 | total=5"` (stdout capture, distinct from Scenario 1).
- Verify the left-to-right accumulation order: partial sums `0 → 1 → 2 → 4 → 5` confirm each leaf is added in the composite's declared order.
- Verify each `Step` leaf contributes its `cost` to the composite parent exactly once.
- Verify the lambda captures no external state — the composite aggregation is driven purely by the leaf-to-total relationship.
- Testing approach: stdout capture; tracing partial sums to confirm left-to-right traversal; assert lambda is a pure function with no captured variables.

### How the Test Cases Were Developed
TC-01 anchors the total composite result. TC-02 validates the Scenario 2 label to detect scenario-numbering copy errors across the composite example set. TC-03 traces the composite accumulation order step-by-step, making each leaf contribution individually verifiable. TC-04 frames the test in Composite terms — each `Step` is a composite child node contributing to a parent sum — reinforcing the pattern's semantics. TC-05 checks the stateless lambda, which is needed for safe repeated traversal of the composite. TC-06 provides exit-code verification.

## Overview
Demonstrates the Composite Pattern (Scenario 2) by aggregating the `cost` field of a four-element `Step` array via `std::accumulate` and printing the total.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** Composite
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct summation of four Step costs
- **Given:** `constexpr std::array<Step, 4> flow{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` runs over the full range with initial value `0`
- **Then:** `total` equals `5`

### TC-02: Output line is labeled Scenario 2
- **Given:** `total=5`
- **When:** `std::cout` outputs
- **Then:** Stdout contains `"Composite Pattern | Scenario 2 | total=5"`

### TC-03: Lambda correctly accumulates in left-to-right order
- **Given:** Array elements at indices 0–3 have costs `1,1,2,1`
- **When:** Lambda is invoked for each element in order
- **Then:** Partial sums are `0→1→2→4→5`

### TC-04: All four Steps are composite children, each contributing to parent total
- **Given:** The `Step` array models composite leaf nodes
- **When:** Accumulated
- **Then:** Each leaf's `cost` is summed into the composite total

### TC-05: Lambda captures no external state
- **Given:** `[](int sum, const Step& s){ return sum + s.cost; }`
- **When:** Invoked
- **Then:** No side effects; result depends only on its arguments

### TC-06: Program terminates normally
- **Given:** All steps complete
- **When:** `main` returns
- **Then:** Exit code is `0`

## Edge Cases
- `Step{0}` as any element reduces `total` by `1` compared to `Step{1}`.
- Negative `cost` values are valid `int` additions and are handled correctly.
- No exceptions are thrown since all operations are on basic integer arithmetic.

## Expected Outputs / Assertions
- Stdout line: `"Composite Pattern | Scenario 2 | total=5"`
- `total == 5`
- Return value of `main` is `0`
