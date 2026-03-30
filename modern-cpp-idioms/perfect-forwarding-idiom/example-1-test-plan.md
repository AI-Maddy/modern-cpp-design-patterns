# Test Plan: example-1

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 1 of the Perfect Forwarding idiom context by accumulating `Step::cost` values from a `constexpr std::array<Step, 4>` using `std::accumulate` and a stateless lambda. The lambda receives each `Step` via `const Step&` — forwarding the element to the sum expression without copying it — and produces an immutable `const int total` printed with a `"Scenario 1"` label.

### What to Test & How
- Assert `total == 5` for `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial value `0` (in-process value check).
- Capture stdout and assert the exact string `"Perfect Forwarding Idiom | Scenario 1 | total=5"` (stdout capture).
- Verify the lambda's arithmetic: for `sum=0, Step{1}`, the result is `1`; for `sum=3, Step{2}`, the result is `5` (isolated arithmetic checks).
- Confirm all four elements contribute by testing that zeroing any single element reduces the total by its cost.
- Verify `const int total` is assigned exactly once and remains readable throughout the rest of `main`.

### How the Test Cases Were Developed
TC-01 is the primary correctness case from the fixed data. TC-02 validates the Scenario 1 label. TC-03 isolates lambda arithmetic for two known input pairs. TC-04 confirms element coverage using cost-zeroing substitution. TC-05 tests the single-assignment property of `const int total`. TC-06 uses a zero-cost substitution edge case to confirm the sensitivity of each element.

## Overview
Demonstrates Scenario 1 of the Perfect Forwarding idiom by accumulating `Step::cost` values from a four-element array and printing the labeled total.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Perfect Forwarding Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Total of {1,1,2,1} is 5
- **Given:** `constexpr std::array<Step,4>`
- **When:** `std::accumulate` with initial `0`
- **Then:** `total == 5`

### TC-02: Scenario 1 label in output
- **Given:** Normal execution
- **When:** cout runs
- **Then:** stdout is `"Perfect Forwarding Idiom | Scenario 1 | total=5\n"`

### TC-03: Lambda computes addition without side effects
- **Given:** Lambda `[](int sum, const Step& s) { return sum + s.cost; }`
- **When:** Called
- **Then:** No modification of external state; pure function of arguments

### TC-04: Four elements contribute to total
- **Given:** Array of size 4
- **When:** Full range iterated
- **Then:** Lambda called exactly four times

### TC-05: `const int total` is assigned once
- **Given:** `const int total = std::accumulate(...)`
- **When:** Single statement executed
- **Then:** `total` holds `5` for the lifetime of `main`

### TC-06: Zero costs leave total unchanged
- **Given:** Replace any step cost with `0`
- **When:** Accumulated
- **Then:** Total reduced by original cost of that step

## Edge Cases
- Empty array range: total equals `0`
- Negative costs: total can underflow
- `INT_MAX` initial value: first addition causes overflow (UB)
- All steps same cost: total = 4 * cost

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Perfect Forwarding Idiom | Scenario 1 | total=5\n"`
- `main` returns `0`
