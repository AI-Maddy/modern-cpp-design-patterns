# Test Plan: example-3

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 3 file demonstrates the Template Method pattern with an emphasis on the skeleton's determinism: the three-step template (`constexpr` array → `std::accumulate` with stateless lambda → `std::cout`) contains no non-deterministic elements, so repeated execution of the template always produces the same output — the template guarantees reproducibility by design.

### What to Test & How
- Verify the deterministic template execution of `{1, 1, 2, 1}` always produces total=5 — accumulate result comparison, checked multiple times.
- Verify the Scenario 3 label appears in stdout — exact string check.
- Verify the algorithm hook (step 2) is scenario-independent — the lambda and flow array are the same in all five template-method examples.
- Verify stdout contains "Template Method Pattern | Scenario 3 | total=5" — stdout capture.
- Verify the accumulate hook returns `int` — the skeleton's step 2 result type is `int`, matching `const int total`.
- Verify the template skeleton cannot produce a different total without modifying the lambda or array — the skeleton is deterministic by construction.

### How the Test Cases Were Developed
TC-01 is the canonical template result. TC-02 checks the Scenario 3 label. TC-03 emphasises the scenario-independence of the algorithm hook — since all five Template Method examples share the same hook (lambda) and data, the algorithm step is invariant. TC-04 validates the full output format. TC-05 tests the return type of the algorithm hook to confirm `const int total` can receive the accumulate result without type conversion. TC-06 confirms the template's determinism: the fixed skeleton (same array, same lambda, same initial) always produces total=5.

## Overview
Demonstrates Scenario 3 of the Template Method pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-3.cpp`
- **Pattern:** Template Method
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value 0
- **Then:** The computed total equals 5

### TC-02: Output label is "Scenario 3"
- **Given:** The program runs
- **When:** stdout is captured
- **Then:** The line contains "Scenario 3"

### TC-03: The template method algorithm step (accumulate) does not depend on Scenario number
- **Given:** All five template-method example files share the same lambda and flow array
- **When:** Each is run
- **Then:** All produce `total=5`

### TC-04: Printed output contains the Scenario 3 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Template Method Pattern | Scenario 3 | total=5`

### TC-05: The accumulate step returns the sum type (int) as specified by the initial value type
- **Given:** Initial value 0 of type `int`
- **When:** Accumulate runs and returns
- **Then:** The return type is `int` and the result is 5

### TC-06: The fixed template skeleton cannot produce a different total without changing the lambda or array
- **Given:** The current template (same array, same lambda, same initial)
- **When:** The program is run repeatedly
- **Then:** Always produces `total=5`

## Edge Cases
- Providing a mutable lambda that captures an external counter would break the template purity
- Using a non-trivial Step struct with constructors would still work with this template
- A flow of zero steps is a valid edge case; the template would still complete with `total=0`

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Template Method Pattern | Scenario 3 | total=5\n`
- Program exits with return code 0
