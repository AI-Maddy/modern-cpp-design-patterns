# Test Plan: example-5.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example closes the five-scenario Adapter series by again using a cost-extracting lambda to adapt `Step` objects into a plain integer for `std::accumulate`. It reinforces that the Adapter pattern is purely structural — the `Step` struct's interface is not changed, but the lambda bridges it to a different (algorithmic) interface. The step-by-step lambda trace `(0,Step{1})→1`, `(1,Step{1})→2`, `(2,Step{2})→4`, `(4,Step{1})→5` makes each adapter invocation individually verifiable.

### What to Test & How
- Verify `total == 5` for the `constexpr` array `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial value `0`.
- Verify stdout line is exactly `"Adapter Pattern | Scenario 5 | total=5"` (stdout capture to confirm this is not labeled as any earlier scenario).
- Verify each lambda call's return value: `(0,Step{1})→1`, `(1,Step{1})→2`, `(2,Step{2})→4`, `(4,Step{1})→5`.
- Verify `const Step&` prevents mutation — the lambda reads `s.cost` read-only throughout all four invocations.
- Verify exactly one output line with one trailing `"\n"` — no debug or extra output.
- Testing approach: stdout capture for full-program output; unit-level lambda testing with the four specific `(sum, Step)` pairs; assert `flow` remains unchanged using the `constexpr` compile-time guarantee.

### How the Test Cases Were Developed
TC-01 establishes the final ground-truth result for the five-scenario series. TC-02 verifies the `"Scenario 5"` label to guard against copy-paste from earlier scenarios. TC-03 decomposes the adapter into its four individual invocations — one per element — providing full step-level coverage of the `return sum + s.cost` expression. TC-04 tests the immutability constraint imposed by `const Step&`. TC-05 was added because all five scenario programs are structurally identical; a single-line output check distinguishes any accidental extra `std::cout` call. TC-06 confirms clean exit.

## Overview
Demonstrates the Adapter Pattern (Scenario 5) by accumulating the `cost` field of a fixed four-element `Step` array using `std::accumulate`, then printing the total to stdout.

## Unit Under Test
- **File:** `example-5.cpp`
- **Pattern:** Adapter
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct summation of four Step costs
- **Given:** A `constexpr` array `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` is called with initial value `0`
- **Then:** `total` equals `5`

### TC-02: Output string matches expected pattern for Scenario 5
- **Given:** Accumulation yields `total=5`
- **When:** `std::cout` formats and prints the result
- **Then:** The exact line `"Adapter Pattern | Scenario 5 | total=5"` is printed to stdout

### TC-03: Lambda accumulates by value addition only
- **Given:** Lambda `[](int sum, const Step& s){ return sum + s.cost; }`
- **When:** Called with `(0, Step{1})`
- **Then:** Returns `1`; called with `(1, Step{1})` returns `2`; called with `(2, Step{2})` returns `4`; called with `(4, Step{1})` returns `5`

### TC-04: Scenario label "5" uniquely identifies this file's output
- **Given:** Scenarios 1–5 all share the same array and algorithm
- **When:** This executable runs
- **Then:** The string `"Scenario 5"` differentiates this output from scenarios 1–4

### TC-05: `const Step&` parameter prevents mutation of array elements
- **Given:** The lambda takes `const Step&`
- **When:** The lambda body executes
- **Then:** `s.cost` is read-only; no element of `flow` is modified

### TC-06: Program terminates normally with exit code 0
- **Given:** Accumulate and print succeed without exceptions
- **When:** `main` returns `0`
- **Then:** Process exits with code `0`

## Edge Cases
- Mixing positive and negative `cost` values would still produce the correct algebraic sum.
- Reordering the `Step` values in the array would change intermediate sums but not the final total (addition is commutative).
- The `constexpr` qualifier ensures the array is immutable at runtime.

## Expected Outputs / Assertions
- Stdout line: `"Adapter Pattern | Scenario 5 | total=5"`
- `total == 5`
- Return value of `main` is `0`
