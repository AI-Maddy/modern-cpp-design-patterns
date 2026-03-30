# Test Plan: example-2

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 2 file demonstrates the Template Method pattern by showing that the three-step skeleton (define data → apply algorithm → print) is consistent across all five example files — only the printed scenario label changes, confirming the template structure is invariant while the output label is the only customised element in this series.

### What to Test & How
- Verify the Scenario 2 template execution of `{1, 1, 2, 1}` produces total=5 — accumulate result comparison.
- Verify the Scenario 2 label appears in stdout — exact string check.
- Verify all five template-method examples share the same three-step skeleton and produce total=5 — cross-scenario consistency.
- Verify stdout contains "Template Method Pattern | Scenario 2 | total=5" — stdout capture.
- Verify the lambda hook in step 2 is the customisable "hook" step — if replaced by a different lambda the template still runs but gives a different total.
- Verify changing the data step (step 1) to `{3, 3}` while keeping the same algorithm hook gives a different total (6).

### How the Test Cases Were Developed
TC-01 is the canonical template result. TC-02 checks the Scenario 2 label. TC-03 confirms cross-scenario template consistency — since all five examples share the same skeleton, they must all produce total=5. TC-04 validates the full output format. TC-05 tests hook variability: if the lambda (step 2 hook) were replaced, the template still runs but produces a different total. TC-06 tests data-step variability: if `flow` (step 1) were changed to `{3, 3}`, the same algorithm hook gives total=6 — showing step 1 is also a variable element of the template.

## Overview
Demonstrates Scenario 2 of the Template Method pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** Template Method
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value 0
- **Then:** The computed total equals 5

### TC-02: Output label is "Scenario 2"
- **Given:** The program runs
- **When:** stdout is captured
- **Then:** The line contains "Scenario 2"

### TC-03: The three-step template (define data, apply algorithm, print) is consistent across all examples
- **Given:** All five template-method example files
- **When:** Each is inspected
- **Then:** All follow the same structural template; only the printed label differs

### TC-04: Printed output contains the Scenario 2 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Template Method Pattern | Scenario 2 | total=5`

### TC-05: The algorithm step is supplied as a lambda to std::accumulate
- **Given:** Lambda passed as the binary operation
- **When:** Accumulate is called
- **Then:** The lambda provides the "hook" in the template method — the customisable algorithm step

### TC-06: Changing the data step (different flow array) while keeping the same algorithm step gives a different total
- **Given:** Hypothetical array `{3, 3}` with the same lambda
- **When:** Accumulate runs
- **Then:** Total is 6, confirming the data step is independent from the algorithm step

## Edge Cases
- A flow of size 1 with cost=5 satisfies the template and gives total=5
- The template always ends with a print step; an empty flow prints `total=0`
- The template is fixed; reordering the three steps would require code change

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Template Method Pattern | Scenario 2 | total=5\n`
- Program exits with return code 0
