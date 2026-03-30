# Test Plan: example-5.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
Scenario 5 is the final Prototype example: a `constexpr` array of four `Step` products — each trivially copyable — is accumulated by a stateless lambda to produce the total cost under the "Scenario 5" label. As the closing scenario, this file confirms that the prototype copy contract (`Step` is copyable, copies are independent, and the source array is unmodified after accumulation) is consistently upheld at the end of the series, and that all five scenarios share the same product structure and produce the same total.

### What to Test & How
- Accumulation total: assert `std::accumulate` over `{1, 1, 2, 1}` from seed `0` returns `5`.
- Output format: assert stdout matches exactly `Prototype Pattern | Scenario 5 | total=5`.
- Lambda exclusivity: call the lambda with `sum=0` and `Step{5}` and assert it returns `5` — confirming the `cost` field is the sole contributor.
- Cross-scenario total invariance: run all five prototype example programs and confirm each outputs `total=5`.
- Prototype trivial copy: copy `Step{4}` and assert the clone's `cost` is `4` and the original's `cost` is `4`.
- Process non-hang: assert the program terminates within a 5-second timeout.

### How the Test Cases Were Developed
TC-01 and TC-02 are the primary correctness assertions derived from the `main` function. TC-03 unit-tests the lambda with a single `Step{5}` to confirm the `cost` field is the only data path, ruling out any hidden contribution. TC-04 compares totals across all five scenarios to validate series consistency — a regression check that would catch any scenario whose cost array was accidentally modified. TC-05 directly tests the Prototype's copy semantics on a standalone `Step` object, verifying clone fidelity in isolation from the array context. TC-06 checks termination within a timeout, which is particularly relevant for a `constexpr` array and a simple fold that should complete near-instantly.

## Overview
Demonstrates the Prototype pattern (Scenario 5) — the final example in the prototype series — by summing the `cost` fields of a four-element `Step` array and printing the labeled total. The "Scenario 5" label closes the five-scenario set.

## Unit Under Test
- **File:** `example-5.cpp`
- **Pattern:** Prototype
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Default input yields total of 5
- **Given:** `constexpr` array `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` runs with initial `0`
- **Then:** `total` equals `5`

### TC-02: Output is labelled "Scenario 5"
- **Given:** Unmodified program
- **When:** `main` completes
- **Then:** Stdout is `Prototype Pattern | Scenario 5 | total=5`

### TC-03: Lambda is the sole mechanism adding cost to sum
- **Given:** Lambda `[](int sum, const Step& s){ return sum + s.cost; }`
- **When:** Called with `sum=0` and a `Step{5}`
- **Then:** Returns `5` — no other arithmetic is present

### TC-04: All five scenarios share the same cost input and produce the same total
- **Given:** All five example programs in the prototype-pattern directory
- **When:** Each is run and its `total=` output is inspected
- **Then:** All output `total=5`; only the "Scenario N" label differs

### TC-05: Step is trivially copyable — prototype clone has same bit representation
- **Given:** `Step{4}` as prototype
- **When:** Copied via `Step clone = proto`
- **Then:** `clone.cost == 4`; copy is independent of original

### TC-06: No infinite loop or hang — program terminates
- **Given:** Normal execution
- **When:** A timeout of 5 seconds is set
- **Then:** Program exits well within the timeout

## Edge Cases
- All zero costs — `total == 0`; output line still printed
- Single-element array — minimum range for `std::accumulate`
- Negative cost — signed arithmetic must produce correct result
- Very large cost causing `int` overflow — undefined behavior; known risk
- `constexpr` correctness — array can be checked with `static_assert` at compile time

## Expected Outputs / Assertions
- Program exits with return code `0`
- Stdout contains exactly: `Prototype Pattern | Scenario 5 | total=5`
- `total` equals `5` for the `{1, 1, 2, 1}` input
