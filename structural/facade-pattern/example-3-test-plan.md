# Test Plan: example-3.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the Facade concept by focusing on correctness at a specific element: `Step{2}` must produce `total=5`, not `total=4`. If the facade's lambda incorrectly read `Step{2}` as `Step{1}` (field-access bug), the facade's simplified total would be wrong. The fact that the facade produces the right total with a non-unit element is the primary correctness signal in this scenario.

### What to Test & How
- Verify `total == 5` for `{Step{1}, Step{1}, Step{2}, Step{1}}` starting from `0`.
- Verify stdout contains `"Facade Pattern | Scenario 3 | total=5"` (stdout capture).
- Verify `Step{2}` does not cause the facade to return an incorrect `total=4` — the facade's lambda must read `s.cost` correctly for non-unit values.
- Verify the lambda is a pure function: calling it twice with `(sum=2, Step{2})` always returns `4`.
- Verify the output format contains two ` | ` separators between the three pipe-delimited fields.
- Testing approach: stdout capture; purity test on lambda with repeated calls; output-format separator check.

### How the Test Cases Were Developed
TC-01 pins the facade's total. TC-02 validates the Scenario 3 label. TC-03 specifically targets the `Step{2}` non-unit element as the critical boundary case: this is the one input where a field-access bug would produce an observable wrong total (`4` vs `5`), making it the highest-value test point in this scenario. TC-04 verifies lambda purity with a concrete re-invocation test. TC-05 decomposes the output into its pipe-separator structure — a format-regression guard. TC-06 closes with the exit-code assertion.

## Overview
Demonstrates the Facade Pattern (Scenario 3) by providing a simplified accumulation interface over `Step` objects and printing the aggregated total.

## Unit Under Test
- **File:** `example-3.cpp`
- **Pattern:** Facade
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct summation of four Step costs
- **Given:** `constexpr std::array<Step, 4> flow{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` runs
- **Then:** `total` equals `5`

### TC-02: Output line is labeled Scenario 3
- **Given:** `total=5`
- **When:** `std::cout` runs
- **Then:** Stdout contains `"Facade Pattern | Scenario 3 | total=5"`

### TC-03: Step{2} does not cause incorrect total
- **Given:** Element at index 2 is `Step{2}`
- **When:** Its `cost` is added
- **Then:** Total is `5`, not `4` (which would result from treating it as `Step{1}`)

### TC-04: Lambda produces the same result when called with the same arguments
- **Given:** Lambda is pure
- **When:** Called twice with `(sum=2, Step{2})`
- **Then:** Both invocations return `4`

### TC-05: Output format uses ` | ` delimiters
- **Given:** `std::cout << "Facade Pattern | Scenario 3 | total=" << total`
- **When:** Output is checked
- **Then:** Two ` | ` separators appear in the output line

### TC-06: Program exits with code 0
- **Given:** Normal execution
- **When:** `main` returns
- **Then:** Exit code is `0`

## Edge Cases
- If array size were 0, `total` would be `0`.
- If all elements were `Step{5}`, `total` would be `20`.
- The `constexpr` qualifier makes compile-time verification of outputs possible.

## Expected Outputs / Assertions
- Stdout line: `"Facade Pattern | Scenario 3 | total=5"`
- `total == 5`
- Return value of `main` is `0`
