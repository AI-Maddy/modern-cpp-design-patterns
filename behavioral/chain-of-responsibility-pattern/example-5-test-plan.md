# Test Plan: example-5

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 5 file is the final demonstration of the Chain of Responsibility pattern in the cost-accumulation series: the four `Step` handlers are chained via `std::accumulate` and the captureless lambda, which passes responsibility for the running total along the chain one handler at a time without capturing any outer state, confirming that the chain mechanism is fully self-contained.

### What to Test & How
- Verify the four-handler chain `{1, 1, 2, 1}` produces total=5 — accumulate result comparison.
- Verify the Scenario 5 label is present and no other scenario number appears in stdout.
- Verify the lambda has an empty capture list and produces output determined solely by its two arguments.
- Verify stdout contains "Chain Of Responsibility Pattern | Scenario 5 | total=5" — stdout capture.
- Verify the array size template parameter matches the number of initializers (4 elements → size 4).
- Verify that replacing the cost=2 handler with cost=0 reduces the total to 3, confirming that handler's contribution.

### How the Test Cases Were Developed
TC-01 is the primary end-to-end regression from the canonical data. TC-02 specifically tests the "Scenario 5" label to confirm this is the last file in the series and that no other scenario number was accidentally used. TC-03 was developed to characterise the lambda's closure properties: an empty capture list means the chain mechanism has no hidden state, which is a key correctness property. TC-04 checks the complete stdout format string. TC-05 verifies the compile-time size invariant, confirming the array type and initializer count are consistent. TC-06 zeroes out the cost=2 handler to measure its isolated contribution to the chain total.

## Overview
Demonstrates Scenario 5 of the Chain of Responsibility pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-5.cpp`
- **Pattern:** Chain of Responsibility
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` runs with initial value 0
- **Then:** The computed total equals 5

### TC-02: Scenario 5 label is distinct from all other scenario files
- **Given:** The program runs to completion
- **When:** The output line is inspected
- **Then:** It contains "Scenario 5" and not any other scenario number

### TC-03: The cost-summing lambda captures nothing from outer scope
- **Given:** The lambda `[](int sum, const Step& s) { return sum + s.cost; }`
- **When:** It is passed to `std::accumulate`
- **Then:** It has no captured state and its output depends solely on its two arguments

### TC-04: Printed output contains the Scenario 5 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Chain Of Responsibility Pattern | Scenario 5 | total=5`

### TC-05: Array size matches template parameter
- **Given:** `std::array<Step, 4>` with exactly four initializers
- **When:** Size is checked at compile time
- **Then:** `flow.size()` equals 4 and iterators span exactly 4 elements

### TC-06: Replacing the step with cost=2 with cost=0 reduces total to 3
- **Given:** An equivalent array `{1, 1, 0, 1}`
- **When:** `std::accumulate` runs
- **Then:** Total equals 3, confirming cost=2 was contributing 2 to the result

## Edge Cases
- An array of size 1 with a single step produces total equal to that step's cost
- Costs of 0 are valid and should not affect any other steps
- The scenario produces identical numeric output to scenarios 1-4 despite the different label

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Chain Of Responsibility Pattern | Scenario 5 | total=5\n`
- Program exits with return code 0
