# Test Plan: example-3.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the Proxy pattern by emphasizing the scoped access control the lambda proxy enforces: each invocation of the lambda exposes only the current `Step` element to the caller — the proxy does not allow look-ahead to adjacent elements or access beyond the currently presented `Step`. The partial-sum trace `0 → 1 → 2 → 4 → 5` confirms that the proxy delivers elements in array order and the accumulator correctly reflects each guarded access.

### What to Test & How
- Verify `total == 5` for `{Step{1}, Step{1}, Step{2}, Step{1}}` starting from `0`.
- Verify stdout contains `"Proxy Pattern | Scenario 3 | total=5"` (stdout capture).
- Verify elements are delivered through the proxy in declaration order: costs seen are `1, 1, 2, 1`.
- Verify the partial-sum trace `0 → 1 → 2 → 4 → 5` reflects correct sequential proxy-mediated access.
- Verify the lambda proxy cannot access neighboring elements — it only receives the current `const Step& s` and the running `int sum`.
- Testing approach: stdout capture; step-by-step trace of partial sums; code inspection confirming `s` exposes only the current element.

### How the Test Cases Were Developed
TC-01 pins the total. TC-02 validates the Scenario 3 label. TC-03 tests the element-delivery order through the proxy — the proxy must forward elements in array-declaration sequence. TC-04 traces partial sums `0 → 1 → 2 → 4 → 5` as four sequential proxy-access checkpoints, one per element, providing per-step correctness evidence. TC-05 explicitly tests that the proxy cannot look ahead to `flow[i+1]` — a Proxy design-constraint derived from the lambda signature having only `(int, const Step&)` parameters. TC-06 closes with the exit-code check.

## Overview
Demonstrates the Proxy Pattern (Scenario 3) by using `std::accumulate` to proxy access to individual `Step::cost` fields and aggregate them into a total.

## Unit Under Test
- **File:** `example-3.cpp`
- **Pattern:** Proxy
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct summation of four Step costs
- **Given:** `constexpr std::array<Step, 4> flow{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` runs
- **Then:** `total` equals `5`

### TC-02: Output line is labeled Scenario 3
- **Given:** `total=5`
- **When:** `std::cout` runs
- **Then:** Stdout contains `"Proxy Pattern | Scenario 3 | total=5"`

### TC-03: Lambda processes elements in declaration order
- **Given:** Array order is `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** Lambda is invoked in iterator order
- **Then:** Costs seen are `1, 1, 2, 1` in that order

### TC-04: Partial sums trace correctly
- **Given:** Initial value `0`, elements `1,1,2,1`
- **When:** Accumulated step-by-step
- **Then:** Partial sums are `0 → 1 → 2 → 4 → 5`

### TC-05: Lambda does not access array neighbors
- **Given:** Lambda receives only `const Step& s` (current element) and `int sum` (running total)
- **When:** Lambda body executes
- **Then:** It cannot access `flow[i+1]` or any other element

### TC-06: Program exits with code 0
- **Given:** Normal execution
- **When:** `main` returns
- **Then:** Exit code is `0`

## Edge Cases
- The proxy (lambda) exposes only the current element, preventing look-ahead access.
- Replacing `Step{2}` at index 2 with `Step{1}` would give `total=4`.
- The `constexpr` keyword allows static analysis tools to verify the total at compile time.

## Expected Outputs / Assertions
- Stdout line: `"Proxy Pattern | Scenario 3 | total=5"`
- `total == 5`
- Return value of `main` is `0`
