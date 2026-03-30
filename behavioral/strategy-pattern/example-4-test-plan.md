# Test Plan: example-4

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 4 file demonstrates the Strategy pattern with a focus on the strategy's computational complexity: the sum strategy lambda has O(1) complexity per element (a single addition), making the overall `std::accumulate` call O(N) in the number of steps — the strategy's efficiency can be characterised independently of the data it processes, which is a key advantage of the Strategy pattern.

### What to Test & How
- Verify the O(1)-per-element sum strategy applied to `{1, 1, 2, 1}` produces total=5 — accumulate result comparison.
- Verify the Scenario 4 label appears in stdout — exact string check.
- Verify the strategy has O(1) complexity per element — lambda body is a single addition with no loops or recursion.
- Verify stdout contains "Strategy Pattern | Scenario 4 | total=5" — stdout capture.
- Verify the strategy result equals the arithmetic sum `1+1+2+1 = 5` — cross-check with manual calculation.
- Verify strategy independence from data — the same sum strategy on `{1, 4}` gives total=5; the strategy is not hardwired to produce 5.

### How the Test Cases Were Developed
TC-01 is the canonical sum-strategy result. TC-02 checks the Scenario 4 label. TC-03 characterises the O(1) per-element complexity of the lambda — no loops, no recursion, just a single addition — confirming the strategy's efficiency guarantees. TC-04 validates the full output format. TC-05 cross-checks the result with manual arithmetic: `1+1+2+1=5`, confirming the strategy implements exactly this calculation. TC-06 demonstrates strategy independence by applying it to a different dataset (`{1, 4}` → total=5) that also sums to 5, confirming the strategy is not hardcoded to any specific data.

## Overview
Demonstrates Scenario 4 of the Strategy pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-4.cpp`
- **Pattern:** Strategy
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value 0
- **Then:** The computed total equals 5

### TC-02: Output label is "Scenario 4"
- **Given:** The program runs
- **When:** stdout is captured
- **Then:** The line contains "Scenario 4"

### TC-03: The sum-strategy lambda has complexity O(1) per element
- **Given:** Lambda body `return sum + s.cost;`
- **When:** Called for each of the 4 elements
- **Then:** No nested loops or recursive calls; runtime is proportional to array size

### TC-04: Printed output contains the Scenario 4 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Strategy Pattern | Scenario 4 | total=5`

### TC-05: The strategy result equals the sum of all individual costs: 1+1+2+1=5
- **Given:** Costs `{1, 1, 2, 1}`
- **When:** Evaluated individually
- **Then:** 1+1+2+1 = 5, which matches the accumulate result

### TC-06: Strategy pattern allows swapping the combination logic without changing the data
- **Given:** The flow array remains `{1, 1, 2, 1}` and only the lambda changes
- **When:** Different lambdas are substituted
- **Then:** Different results emerge (sum=5, product=2, max=2), confirming strategy independence from data

## Edge Cases
- Array with all costs=1 gives total=N (N=array size)
- Costs of 0 act as neutral elements for the sum strategy
- A strategy based on division would require non-zero costs to avoid division by zero

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Strategy Pattern | Scenario 4 | total=5\n`
- Program exits with return code 0
