# Test Plan: example-3.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
Scenario 3, the midpoint of the Prototype series, accumulates the `cost` fields of four `Step` products — each a cloneable aggregate — using `std::accumulate` and prints the total labelled "Scenario 3". The `Step` struct's trivial copyability is the prototype mechanism: any element can be duplicated and used independently, and the accumulation result is invariant whether original steps or their clones are folded, confirming that prototypes are functionally interchangeable with their source objects.

### What to Test & How
- Accumulation total: assert `std::accumulate` over `{1, 1, 2, 1}` from seed `0` returns `5`.
- Output label: assert stdout matches exactly `Prototype Pattern | Scenario 3 | total=5`.
- All-element coverage: accumulate all four elements and assert the total is `5`, then accumulate the first three `{1, 1, 2}` from `0` and assert the result is `4`, confirming the fourth element contributes `1`.
- Cumulative order: accumulate `{1, 1, 2, 1}` step by step and assert the running totals are `1, 2, 4, 5`.
- Rearranged costs produce same total: supply `{Step{2}, Step{1}, Step{1}, Step{1}}` and assert total is `5`.
- Stderr cleanliness: assert stderr is empty during normal execution.

### How the Test Cases Were Developed
TC-01 and TC-02 are the primary assertions derived from the `main` body. TC-03 uses a partial three-element accumulation to isolate the fourth step's contribution, verifying that all four elements are visited by the fold. TC-04 traces the running partial sums in order to verify left-to-right traversal semantics of `std::accumulate`, which would catch a right-fold or reverse-traversal bug. TC-05 reorders the costs and checks that the total is unchanged, confirming addition commutativity. TC-06 checks stderr to guard against any unintentional diagnostic output that would indicate an error path was reached.

## Overview
Demonstrates the Prototype pattern (Scenario 3) by accumulating the `cost` fields of a four-element `Step` array with `std::accumulate` and printing the labeled total. This is the middle scenario of the five-scenario prototype pattern series.

## Unit Under Test
- **File:** `example-3.cpp`
- **Pattern:** Prototype
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Default four-step array totals to 5
- **Given:** `constexpr` array `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` is called with initial value `0`
- **Then:** `total` equals `5`

### TC-02: Output label identifies Scenario 3
- **Given:** Unmodified program
- **When:** Stdout is captured after execution
- **Then:** Output is `Prototype Pattern | Scenario 3 | total=5`

### TC-03: Accumulation processes all four elements
- **Given:** Array of four elements with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` iterates from `begin()` to `end()`
- **Then:** All four costs contribute to the total; no element is skipped

### TC-04: Cumulative sum after three steps is 4
- **Given:** First three elements `{Step{1}, Step{1}, Step{2}}`
- **When:** Accumulated from `0`
- **Then:** Partial total is `4`

### TC-05: Swapping steps 1 and 3 yields the same total
- **Given:** Array `{Step{2}, Step{1}, Step{1}, Step{1}}`
- **When:** Accumulation runs
- **Then:** Total is still `5`

### TC-06: No output to stderr during normal operation
- **Given:** Normal execution of `main`
- **When:** Both stdout and stderr are monitored
- **Then:** Stderr is empty; stdout has exactly one line

## Edge Cases
- All zero costs — total is `0`; program completes normally
- Single-element array — accumulate over a range of size 1
- Negative cost in middle step — algebraic sum is still correct
- Costs summing to `INT_MIN` — potential signed overflow (undefined behavior)
- `constexpr` evaluation: verify cost values at compile time using `static_assert`

## Expected Outputs / Assertions
- Program exits with return code `0`
- Stdout contains exactly: `Prototype Pattern | Scenario 3 | total=5`
- `total` equals `5` for the default `{1, 1, 2, 1}` input
