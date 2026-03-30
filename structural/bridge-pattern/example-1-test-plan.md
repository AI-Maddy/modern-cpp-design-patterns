# Test Plan: example-1.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the Bridge pattern by separating the traversal abstraction (`std::accumulate` iterating over the `flow` array) from the cost-extraction implementation (the lambda `[](int sum, const Step& s){ return sum + s.cost; }`). The lambda bridges the `Step` struct's domain interface to the integer-fold abstraction, meaning the accumulation logic does not need to know the internal layout of `Step` — the bridge (lambda) provides the implementation detail.

### What to Test & How
- Verify `total == 5` for `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial accumulator `0`.
- Verify stdout contains `"Bridge Pattern | Scenario 1 | total=5"` (stdout capture).
- Verify the initial accumulator value is `0`, confirming the bridge starts the fold correctly.
- Verify all four elements are visited: the full `[begin, end)` range must be consumed by the bridge.
- Verify the lambda is stateless and side-effect-free — it reads `s.cost` only via `const Step&` and captures nothing.
- Testing approach: stdout capture for the output assertion; unit-test the lambda bridge with explicit `(sum, Step)` pairs to verify each bridged computation.

### How the Test Cases Were Developed
TC-01 provides the foundational correctness check using the fixed `constexpr` input. TC-02 validates the output label to detect scenario-numbering errors, since all five bridge scenario files share identical computation. TC-03 and TC-04 decompose the bridge's two internal contracts: the zero-initialization guarantee and the full-range traversal guarantee. TC-05 tests the statelessness property of the bridge implementation (lambda), which is a key structural requirement of the Bridge pattern — the implementation must be independently substitutable. TC-06 closes with the process-level exit check.

## Overview
Demonstrates the Bridge Pattern (Scenario 1) by summing the `cost` field of a fixed four-element `Step` array via `std::accumulate` and printing the result to stdout.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Bridge
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct summation of four Step costs
- **Given:** `constexpr std::array<Step, 4> flow{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate(flow.begin(), flow.end(), 0, lambda)` is called
- **Then:** `total` equals `5`

### TC-02: Output line identifies pattern and scenario
- **Given:** `total=5`
- **When:** `std::cout` prints the result
- **Then:** Stdout contains `"Bridge Pattern | Scenario 1 | total=5"`

### TC-03: Accumulation starts at zero
- **Given:** The third argument to `std::accumulate` is `0`
- **When:** The lambda is first invoked
- **Then:** The initial sum passed to the lambda is `0`

### TC-04: All four elements contribute to total
- **Given:** The array has exactly 4 `Step` elements
- **When:** The full iterator range `[begin, end)` is traversed
- **Then:** All four `cost` values are added; omitting any element would yield a different total

### TC-05: Lambda is stateless and side-effect-free
- **Given:** The lambda `[](int sum, const Step& s){ return sum + s.cost; }` captures nothing
- **When:** Invoked multiple times
- **Then:** Each invocation returns `sum + s.cost` with no observable side effects

### TC-06: Program exits with code 0
- **Given:** Accumulate and print complete without exceptions
- **When:** `main` returns `0`
- **Then:** Process exit code is `0`

## Edge Cases
- If `flow` were empty, `std::accumulate` would return the initial value `0`.
- Negative `cost` values are handled correctly by integer addition.
- The `constexpr` array is immutable; its contents cannot change at runtime.

## Expected Outputs / Assertions
- Stdout line: `"Bridge Pattern | Scenario 1 | total=5"`
- `total == 5`
- Return value of `main` is `0`
