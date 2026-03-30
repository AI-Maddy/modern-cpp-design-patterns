# Test Plan: example-5.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This final Flyweight scenario confirms that the lambda's addition-only operation is the correct extrinsic aggregation behavior: it adds each flyweight instance's `cost` to the running total without any conditional branching, division, or modulo logic. Because all inputs are `constexpr`, the compiler may evaluate the total at compile time, representing the strongest possible form of flyweight extrinsic-cost verification — the result is known before the program even runs.

### What to Test & How
- Verify `total == 5` for `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial `0`.
- Verify stdout contains `"Flyweight Pattern | Scenario 5 | total=5"` (stdout capture).
- Verify `"Scenario 5"` is the last in the flyweight series — numerically highest, no Scenario 6 exists.
- Verify the lambda uses only integer addition (`sum + s.cost`) with no branching — extrinsic aggregation is unconditional.
- Verify exactly one output line ending in `"\n"` — `main` has a single `std::cout` statement.
- Testing approach: stdout capture; lambda source inspection for addition-only; single-line output assertion.

### How the Test Cases Were Developed
TC-01 pins the final extrinsic total. TC-02 and TC-03 together validate the output: TC-02 checks the exact string and TC-03 establishes the scenario is the series-final, guarding against label-numbering errors. TC-04 isolates the addition-only extrinsic aggregation operation — derived by considering what a subtractive or conditional lambda would produce, which would differ from `5`. TC-05 checks single-line output completeness, derived from reading the single `std::cout` statement in `main`. TC-06 provides the exit-code assertion.

## Overview
Demonstrates the Flyweight Pattern (Scenario 5) by reusing the `Step` type definition across multiple instances and accumulating their `cost` via `std::accumulate`.

## Unit Under Test
- **File:** `example-5.cpp`
- **Pattern:** Flyweight
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct summation of four Step costs
- **Given:** `constexpr std::array<Step, 4> flow{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` runs with initial `0`
- **Then:** `total` equals `5`

### TC-02: Output line is labeled Scenario 5
- **Given:** `total=5`
- **When:** `std::cout` runs
- **Then:** Stdout contains `"Flyweight Pattern | Scenario 5 | total=5"`

### TC-03: Scenario 5 is the highest-numbered flyweight scenario
- **Given:** Scenarios 1–5 in the flyweight directory
- **When:** Scenario 5 runs
- **Then:** Its label is `"Scenario 5"`, numerically the last

### TC-04: Lambda body performs only addition
- **Given:** `return sum + s.cost`
- **When:** Lambda executes
- **Then:** No division, modulo, or branching logic is involved

### TC-05: No output other than the single total line
- **Given:** Only one `std::cout` statement
- **When:** Program runs
- **Then:** Exactly one line ending in `"\n"` is emitted

### TC-06: Program terminates with code 0
- **Given:** All operations succeed
- **When:** `main` returns `0`
- **Then:** Exit code is `0`

## Edge Cases
- An empty array causes `std::accumulate` to return `0` (the initial value).
- All `Step{1}` elements would give `total=4` instead of `5`.
- The `constexpr` guarantee makes `total` potentially determinable at compile time.

## Expected Outputs / Assertions
- Stdout line: `"Flyweight Pattern | Scenario 5 | total=5"`
- `total == 5`
- Return value of `main` is `0`
