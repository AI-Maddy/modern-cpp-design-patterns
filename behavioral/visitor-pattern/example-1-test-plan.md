# Test Plan: example-1

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 1 file demonstrates the Visitor pattern where the lambda is the visitor and each `Step` struct is a visitable element: the visitor extracts the `cost` field from each element and accumulates it into a running total, without the `Step` struct needing to know what the visitor does with the data — the visitor defines the operation, and the visitable elements provide only the data.

### What to Test & How
- Verify the cost-extraction visitor applied to all four Steps `{1, 1, 2, 1}` produces total=5 — accumulate result comparison.
- Verify the lambda acts as a visitor that extracts and accumulates `cost` from each Step.
- Verify the visitor visits all four Steps exactly once — lambda called 4 times in sequence.
- Verify stdout contains "Visitor Pattern | Scenario 1 | total=5" — stdout capture.
- Verify the visitor does not modify visited elements — `const Step& s` ensures read-only access.
- Verify a different visitor (counting Steps with cost > 1) would give result=1, not 5 — visitor interchangeability.

### How the Test Cases Were Developed
TC-01 is the primary visitor result from the four-element visitation. TC-02 establishes the lambda's visitor role — it receives each `const Step& s` and extracts `s.cost`. TC-03 confirms all four elements are visited exactly once, which is a fundamental Visitor pattern contract. TC-04 checks the Scenario 1 label. TC-05 tests the visitor's read-only access to elements — the Visitor pattern should not alter the elements it visits. TC-06 substitutes a counting visitor to demonstrate that different visitors produce different results from the same elements, confirming the visitor is the variable component.

## Overview
Demonstrates Scenario 1 of the Visitor pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Visitor
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value 0
- **Then:** The computed total equals 5

### TC-02: Lambda acts as a visitor that extracts and accumulates the cost field
- **Given:** Lambda `[](int sum, const Step& s) { return sum + s.cost; }`
- **When:** It visits each Step
- **Then:** It accumulates the cost field from each visited element

### TC-03: The visitor visits all four Steps exactly once
- **Given:** A four-element array
- **When:** `std::accumulate` drives the visitation
- **Then:** Lambda is called with each of the four Steps in sequence

### TC-04: Printed output contains the Scenario 1 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Visitor Pattern | Scenario 1 | total=5`

### TC-05: The visitor (lambda) does not modify the visited elements
- **Given:** `const Step& s` in the lambda parameter
- **When:** The lambda reads `s.cost`
- **Then:** The Step is not modified; only its data is read

### TC-06: A different visitor (e.g., counting steps above cost=1) would produce a different result
- **Given:** Hypothetical lambda `[](int cnt, const Step& s) { return cnt + (s.cost > 1 ? 1 : 0); }`
- **When:** Applied to `{1, 1, 2, 1}`
- **Then:** Result would be 1 (only one step with cost>1), showing the visitor controls the computation

## Edge Cases
- An empty array produces total=0 (visitor is never called)
- A visitor that always returns 0 would produce total=0
- Negative costs are valid inputs for the cost-summing visitor

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Visitor Pattern | Scenario 1 | total=5\n`
- Program exits with return code 0
