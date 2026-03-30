# Test Plan: example-5.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
Scenario 5 concludes the Builder pattern series with the same `Step`-array-plus-`std::accumulate` assembly idiom used in Scenarios 1–4. As the terminal example, it confirms that the builder's cost-accumulation contract holds for the final scenario label and that the `constexpr` source array is not modified by the fold operation — a property guaranteed by the `const Step&` parameter in the lambda, which is essential for reuse of a prototype assembly plan across multiple builds.

### What to Test & How
- Accumulation total: assert `std::accumulate` over `{1, 1, 2, 1}` with seed `0` returns `5`.
- Output format: assert stdout matches exactly `Builder Pattern | Scenario 5 | total=5`.
- Lambda statelessness: invoke the lambda with identical arguments twice and assert the return value is identical and no external variable changes.
- Unit-cost array scaling: supply four `Step{1}` values and assert total equals array size (`4`).
- Source array immutability: after accumulation, inspect each `flow[i].cost` and assert values are unchanged.
- Process termination: assert the program exits with code `0` and produces exactly one stdout line.

### How the Test Cases Were Developed
TC-01 and TC-02 are the direct regression cases from the `main` function. TC-03 tests lambda statelessness because a lambda that captures or mutates external state would break the builder's idempotent assembly guarantee — the same plan should always yield the same total regardless of how many times it is evaluated. TC-04 uses all-unit-cost steps to confirm the accumulation count matches array size exactly, catching any iteration boundary error. TC-05 verifies source array immutability after the fold, which is the postcondition that allows the `constexpr` assembly plan to be reused without re-initialisation. TC-06 checks single-line output and clean exit as terminal integration assertions for the final scenario in the series.

## Overview
Demonstrates the Builder pattern (Scenario 5) — the final scenario in the builder series — by accumulating the `cost` fields of a four-element `Step` array using `std::accumulate` and printing the labeled total.

## Unit Under Test
- **File:** `example-5.cpp`
- **Pattern:** Builder
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Default four-step flow produces total of 5
- **Given:** `constexpr` array with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial sum `0`
- **Then:** `total` equals `5`

### TC-02: Output line is correctly labelled Scenario 5
- **Given:** Unmodified program
- **When:** `main` runs to completion
- **Then:** Stdout is `Builder Pattern | Scenario 5 | total=5`

### TC-03: Lambda captures no external state
- **Given:** The lambda `[](int sum, const Step& s){ return sum + s.cost; }`
- **When:** Invoked in a different context with the same inputs
- **Then:** Returns the same value; no external variables captured or mutated

### TC-04: Accumulation with all costs equal to 1 gives array size as total
- **Given:** Array of four `Step{1}` elements
- **When:** `std::accumulate` runs
- **Then:** Total equals `4`

### TC-05: Scenario 5 is the terminal example — no further scenarios follow
- **Given:** Directory listing of example-*.cpp files
- **When:** Highest-numbered example is identified
- **Then:** `example-5.cpp` is the last; no `example-6.cpp` exists

### TC-06: Cost addition does not modify the source array
- **Given:** The `constexpr` array `flow`
- **When:** `std::accumulate` runs over it
- **Then:** `flow[0].cost == 1`, `flow[1].cost == 1`, `flow[2].cost == 2`, `flow[3].cost == 1` remain unchanged

## Edge Cases
- All zero costs — total is `0`, label is still printed
- Negative cost in one step — algebraic result must be correct
- Single-step array — `std::accumulate` handles size-1 range
- Large positive costs risking `int` overflow — undefined behavior; document risk
- Using `long long` instead of `int` for accumulator — wider range, no overflow for reasonable inputs

## Expected Outputs / Assertions
- Program exits with return code `0`
- Stdout contains exactly: `Builder Pattern | Scenario 5 | total=5`
- `total` equals `5` for the `{1, 1, 2, 1}` input array
