# Test Plan: example-2

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 2 file demonstrates the Memento pattern with an emphasis on the caretaker's responsibility: the `constexpr std::array<Step, 4>` acts as the caretaker holding four immutable cost mementos, and `std::accumulate` is the originator-restoration process that reads each memento's cost via `s.cost` — the only exposed attribute — to reconstruct the total without accessing any internals beyond the cost field.

### What to Test & How
- Verify the caretaker array `{1, 1, 2, 1}` is restored to total=5 — accumulate result comparison.
- Verify the Scenario 2 label distinguishes this from Scenario 1 — exact stdout string check.
- Verify `Step` has a single `int cost` member — `Step{3}` gives `s.cost == 3`.
- Verify stdout contains "Memento Pattern | Scenario 2 | total=5" — stdout capture.
- Verify the lambda has no mutable closure state — pure restoration logic with no side effects.
- Verify partial restoration: replaying only the last two mementos `{2, 1}` gives sub-total 3.

### How the Test Cases Were Developed
TC-01 is the full restoration result. TC-02 checks the Scenario 2 label. TC-03 tests the `Step` struct's sole member access, which is the narrow interface the Memento pattern exposes for restoration — the caretaker (array) stores the memento but only the `cost` field is accessible during restoration. TC-04 validates the complete output line. TC-05 verifies the lambda is stateless, which is important for the Memento pattern's restoration correctness — a stateful restorer could produce different results on repeated restorations. TC-06 tests partial restoration by limiting the range to the last two mementos.

## Overview
Demonstrates Scenario 2 of the Memento pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** Memento
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value 0
- **Then:** The computed total equals 5

### TC-02: Output line contains "Scenario 2"
- **Given:** The program runs
- **When:** stdout is captured
- **Then:** The line contains "Scenario 2" as part of the label

### TC-03: The `Step` struct has a single int member called `cost`
- **Given:** `Step s{3}`
- **When:** `s.cost` is accessed
- **Then:** The value is 3

### TC-04: Printed output contains the Scenario 2 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Memento Pattern | Scenario 2 | total=5`

### TC-05: The lambda binary operator is closed over no external mutable state
- **Given:** The lambda `[](int sum, const Step& s) { return sum + s.cost; }`
- **When:** Called with any valid arguments
- **Then:** The result depends only on the arguments, not on any external state

### TC-06: Partial accumulation over last two steps gives 3
- **Given:** Sub-range starting at `flow.begin() + 2`
- **When:** `std::accumulate` runs over the last two elements `{2, 1}`
- **Then:** Result with initial=0 is 3

## Edge Cases
- Supplying an incorrect initial value changes the final total by that amount
- An array where the first element has the largest cost still produces a correct total
- All elements having cost=0 gives total=0

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Memento Pattern | Scenario 2 | total=5\n`
- Program exits with return code 0
