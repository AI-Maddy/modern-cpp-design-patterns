# Test Plan: example-3

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 3 file demonstrates the Chain of Responsibility pattern via cost-chain accumulation: each `Step` struct is a handler node in a four-link chain, and the `constexpr` array combined with `std::accumulate` implements the chain traversal, passing the accumulated cost total from one Step to the next through the stateless lambda without mutating any handler node.

### What to Test & How
- Verify the four-link chain `{1, 1, 2, 1}` produces total=5 — compare accumulate result to expected value.
- Verify the lambda is a pure function with no side effects — confirm the `constexpr` source array is unchanged after accumulation and repeated calls with the same arguments give the same result.
- Verify the `constexpr` array is immutable during chain traversal — source elements remain 1, 1, 2, 1 post-accumulate.
- Verify stdout contains "Chain Of Responsibility Pattern | Scenario 3 | total=5" — stdout capture.
- Verify the program exits with code 0 — process exit status assertion.
- Verify relative contribution of the cost=2 handler — confirm that removing it conceptually reduces total by 2 (from 5 to 3).

### How the Test Cases Were Developed
TC-01 is the primary regression from the `flow` array data. TC-02 and TC-03 focus on the purity and immutability properties specific to this scenario: since the chain passes data only forwards via lambda return values (no captured state), both properties can be tested by confirming the source array is unchanged and the lambda is idempotent. TC-04 checks the exact Scenario 3 label in the output. TC-05 verifies program termination cleanly. TC-06 was chosen to highlight the cost=2 handler's unique contribution to the total (it is the only handler with cost > 1), making it a meaningful boundary case.

## Overview
Demonstrates Scenario 3 of the Chain of Responsibility pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-3.cpp`
- **Pattern:** Chain of Responsibility
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value 0 and the cost-summing lambda
- **Then:** The computed total equals 5

### TC-02: Accumulate lambda is a pure function with no side effects
- **Given:** Any pair `(int sum, const Step& s)`
- **When:** The lambda is invoked
- **Then:** It returns `sum + s.cost` without modifying any external state

### TC-03: Constexpr array is read-only during accumulation
- **Given:** A `constexpr` flow array
- **When:** `std::accumulate` iterates the array
- **Then:** No element is mutated; the array can be reused after the call

### TC-04: Printed output contains the Scenario 3 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Chain Of Responsibility Pattern | Scenario 3 | total=5`

### TC-05: Program returns 0 on successful execution
- **Given:** `main()` completes normally
- **When:** The return statement is reached
- **Then:** The exit code is 0

### TC-06: Step with cost=2 contributes double compared to cost=1 steps
- **Given:** Array `{1, 1, 2, 1}` where one step has cost 2
- **When:** The accumulation runs
- **Then:** Removing that step (conceptually) gives 3, and the actual result 5 shows the step with cost 2 contributed 2 extra units

## Edge Cases
- An array of a single zero-cost step produces total=0
- Integer overflow is not a concern for the given small costs, but should be noted for production code
- Using a different accumulate initial value (e.g., 100) would shift result to 105

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Chain Of Responsibility Pattern | Scenario 3 | total=5\n`
- Program exits with return code 0
