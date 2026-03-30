# Test Plan: example-4

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 4 file demonstrates the Visitor pattern with the visitor acting as a "cost accumulation" operation: the lambda `[](int sum, const Step& s) { return sum + s.cost; }` is specifically a cost-extracting-and-adding visitor, and its result is captured in `const int total` to prevent post-visitation mutation — the visitor's computed total is an immutable snapshot once all four Steps have been visited.

### What to Test & How
- Verify the cost-accumulation visitor applied to all four Steps produces total=5 — accumulate result comparison.
- Verify the Scenario 4 label appears in stdout — exact string check.
- Verify the visitor doubles as a "cost accumulation" function — lambda extracts `cost` and adds to running sum.
- Verify stdout contains "Visitor Pattern | Scenario 4 | total=5" — stdout capture.
- Verify `const int total` preserves the visitor's result after all visitations complete — immutability check.
- Verify an alternative visitor (counting Steps where cost > 1) gives result=1 — demonstrating visitor interchangeability.

### How the Test Cases Were Developed
TC-01 is the canonical cost-accumulation visitor result. TC-02 checks the Scenario 4 label. TC-03 characterises the visitor as a cost-extraction-and-addition operation, which is the specific visitor behaviour in this scenario. TC-04 validates the full output format. TC-05 tests the `const int total` immutability: after all four Steps are visited the result is captured and cannot change before printing. TC-06 substitutes a counting visitor (`cost > 1` test) to give result=1, confirming the cost-accumulation visitor produces a different result from a different visitor applied to the same structure.

## Overview
Demonstrates Scenario 4 of the Visitor pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-4.cpp`
- **Pattern:** Visitor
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

### TC-03: The visitor-pattern lambda correctly doubles as a "cost accumulation" visitor
- **Given:** Lambda `[](int sum, const Step& s) { return sum + s.cost; }`
- **When:** It is used as the binary operation in accumulate
- **Then:** The visitor role is to extract `cost` and add it to the running total

### TC-04: Printed output contains the Scenario 4 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Visitor Pattern | Scenario 4 | total=5`

### TC-05: The `const` qualifier on `total` prevents inadvertent mutation after visitation
- **Given:** `const int total = std::accumulate(...)`
- **When:** Code after the accumulation statement is reached
- **Then:** The value 5 is preserved unchanged until it is printed

### TC-06: Providing a visitor that counts Steps with cost > 1 gives result=1
- **Given:** Hypothetical lambda `[](int cnt, const Step& s){ return cnt + (s.cost > 1 ? 1 : 0); }`
- **When:** Applied to `{1, 1, 2, 1}` with initial=0
- **Then:** Result is 1 (only the step with cost=2 satisfies the condition)

## Edge Cases
- Visiting an empty structure (empty array) returns the initial value 0
- A visitor that ignores the visited element (always returns `sum`) gives `total = initial`
- Steps with negative costs are valid and reduce the accumulated total

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Visitor Pattern | Scenario 4 | total=5\n`
- Program exits with return code 0
