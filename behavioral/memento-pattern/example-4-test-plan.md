# Test Plan: example-4

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 4 file demonstrates the Memento pattern by highlighting that `Step` is an aggregate type with no user-provided constructors, making it a lightweight, transparent memento: the `cost` field is the entire saved state, aggregate initialisation (e.g., `Step{2}`) is the snapshot operation, and the lambda reads `s.cost` as the restore operation to recover the saved value.

### What to Test & How
- Verify restoring all four mementos produces total=5 — accumulate result comparison.
- Verify the Scenario 4 label appears in stdout — exact string check.
- Verify `Step` is an aggregate type — `Step s = {2}` initialises `s.cost` to 2 via aggregate initialisation.
- Verify stdout contains "Memento Pattern | Scenario 4 | total=5" — stdout capture.
- Verify the lambda binary operation takes `sum` by value — no external variable is modified; the return value is the sole output of each restore step.
- Verify cross-scenario consistency — all five Memento examples produce total=5.

### How the Test Cases Were Developed
TC-01 is the canonical restoration result from the `flow` array. TC-02 checks the Scenario 4 label. TC-03 was derived from the aggregate-type nature of `Step`: aggregate initialisation is the Memento snapshot mechanism, and a unit test of `Step{2}` → `s.cost == 2` verifies the snapshot captures the correct value. TC-04 validates the full output format. TC-05 tests the `sum` parameter's by-value semantics in the lambda — no external state is modified during restoration. TC-06 confirms cross-scenario consistency for the five-scenario series.

## Overview
Demonstrates Scenario 4 of the Memento pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-4.cpp`
- **Pattern:** Memento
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

### TC-03: Step struct is an aggregate type with no user-provided constructor
- **Given:** `Step s = {2}`
- **When:** The struct is initialized using aggregate initialization
- **Then:** `s.cost` equals 2

### TC-04: Printed output contains the Scenario 4 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Memento Pattern | Scenario 4 | total=5`

### TC-05: The binary lambda for accumulate takes the accumulator by value
- **Given:** Lambda signature `[](int sum, const Step& s)`
- **When:** The lambda is called with sum=4 and Step{1}
- **Then:** Returns 5 without modifying any external variable

### TC-06: Scenario 4 output is the same numeric total as Scenarios 1, 2, 3, 5
- **Given:** All five memento example files share the same flow array
- **When:** Each is run
- **Then:** All print `total=5`

## Edge Cases
- Resetting the initial accumulator to a different value makes the total incorrect relative to 5
- Sorting the array does not change the result (addition is commutative and associative)
- Zero-length arrays are legal but produce the initial value, not an error

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Memento Pattern | Scenario 4 | total=5\n`
- Program exits with return code 0
