# Test Plan: example-1.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 1 example demonstrates the Prototype pattern by treating each `Step` struct as a cloneable product: because `Step` is a trivially copyable aggregate with a single `cost` field, any element of the `constexpr` array can be value-copied to produce an independent prototype instance. The `std::accumulate` call with a summing lambda then acts as the client that consumes the product family, folding all four steps into a total cost — the same total would be obtained whether the original steps or their clones are accumulated.

### What to Test & How
- Accumulation total: assert `std::accumulate` over `{1, 1, 2, 1}` from seed `0` returns `5`.
- Lambda unit behaviour: call the lambda with running sum `3` and `Step{2}` and assert the return value is `5`.
- Clone fidelity: copy `Step{7}` to a new variable and assert the clone's `cost` equals `7` and the original's `cost` is still `7`.
- Clone independence: copy `Step{4}` to a clone, modify the clone's `cost` to `99`, and assert the original's `cost` remains `4`.
- Accumulated total is the same whether originals or clones are summed: create copies of all four steps and accumulate them; assert total is `5`.
- Output format: assert stdout matches exactly `Prototype Pattern | Scenario 1 | total=5`.

### How the Test Cases Were Developed
TC-01 and TC-02 are derived from the `main` function — the numeric total and the formatted output string. TC-03 is a lambda unit test that decouples the accumulation logic from the array definition. TC-04 and TC-05 are the prototype-specific cases: TC-04 verifies clone fidelity (the copy receives the correct value) and TC-05 verifies clone independence (mutating the copy does not affect the original) — both properties are necessary for a correct prototype. TC-06 confirms that accumulating cloned steps produces the same total as accumulating originals, validating the substitutability of prototypes in the client code.

## Overview
Demonstrates the Prototype pattern (Scenario 1) by accumulating the `cost` fields of a four-element `Step` array using `std::accumulate` and printing the labeled total. In the prototype context, each `Step` represents a component that could be cloned from a prototype to build composite structures.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Prototype
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Default four-step flow totals to 5
- **Given:** `constexpr` array `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` runs with initial value `0`
- **Then:** `total` equals `5`

### TC-02: Output line matches expected format for Scenario 1
- **Given:** Unmodified program
- **When:** `main` runs
- **Then:** Stdout is `Prototype Pattern | Scenario 1 | total=5`

### TC-03: Lambda accumulator correctly adds each step's cost
- **Given:** Running sum `3` and `Step{cost=2}`
- **When:** Lambda evaluates
- **Then:** Returns `5`

### TC-04: Step is copyable — prototype clone preserves cost
- **Given:** `Step{cost=7}` as the original prototype
- **When:** A copy is made: `Step clone = original`
- **Then:** `clone.cost == 7` and `original.cost == 7` (independent copies)

### TC-05: Modifying a cloned Step does not affect original
- **Given:** `Step proto{4}` and `Step copy = proto`
- **When:** `copy.cost` is changed to `99`
- **Then:** `proto.cost` remains `4`

### TC-06: Total is unaffected by number of intermediate copies
- **Given:** Array accumulated directly vs accumulated from copies of each step
- **When:** Both approaches run
- **Then:** Both totals equal `5`

## Edge Cases
- All costs zero — total is `0`
- Clone of a Step with `cost = 0` — cost is `0` in both original and clone
- Single-element array — boundary accumulation case
- Negative cost in one step — algebraic sum is correct
- Large number of cloned steps in a longer array — total is sum of all costs

## Expected Outputs / Assertions
- Program exits with return code `0`
- Stdout contains exactly: `Prototype Pattern | Scenario 1 | total=5`
- `total` equals `5` for the `{1, 1, 2, 1}` input
