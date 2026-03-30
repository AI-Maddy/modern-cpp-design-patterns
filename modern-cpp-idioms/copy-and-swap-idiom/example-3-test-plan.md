# Test Plan: example-3

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 3 of the Copy-and-Swap idiom context by accumulating `Step::cost` values from a fixed `constexpr` array using `std::accumulate` with a stateless lambda. The result is stored in `const int total` — enforcing immutability — and then printed to stdout with a `"Scenario 3"` label, illustrating deterministic, side-effect-free data reduction.

### What to Test & How
- Assert `total == 5` for the canonical `{Step{1}, Step{1}, Step{2}, Step{1}}` array (in-process value check).
- Capture stdout and assert the exact string `"Copy And Swap Idiom | Scenario 3 | total=5"` (stdout capture).
- Verify the lambda is stateless: calling it multiple times with the same arguments always returns the same value (repeatability check).
- Confirm that `const int total` cannot be modified after initialisation (compile-time enforcement, no runtime check needed).
- Test that replacing `Step{2}` with `Step{0}` produces `total == 3` to confirm the sensitivity of the second-largest element.

### How the Test Cases Were Developed
TC-01 is the primary case, derived from the hard-coded `constexpr` data. TC-02 validates the output format requirement specific to Scenario 3. TC-03 and TC-04 cover lambda properties (statelessness and full range coverage) that are preconditions for correct accumulation. TC-05 and TC-06 probe the `const`-correctness and the sensitivity of the `Step{2}` element respectively, forming boundary cases around the only non-unit cost value.

## Overview
Demonstrates Scenario 3 of the Copy-and-Swap idiom by summing `Step::cost` values from a fixed four-element array using `std::accumulate` and printing the labeled result.

## Unit Under Test
- **File:** `example-3.cpp`
- **Pattern:** Copy and Swap Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Correct total for the canonical four-step array
- **Given:** `constexpr std::array<Step, 4> flow{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` is called
- **Then:** `total == 5`

### TC-02: Output label identifies Scenario 3
- **Given:** Program runs successfully
- **When:** stdout is written
- **Then:** Output is `"Copy And Swap Idiom | Scenario 3 | total=5\n"`

### TC-03: Lambda does not capture any external state
- **Given:** The lambda `[](int sum, const Step& s) { return sum + s.cost; }`
- **When:** Inspected for captured variables
- **Then:** Empty capture list `[]`; the lambda is stateless and side-effect-free

### TC-04: `std::accumulate` uses the full range [begin, end)
- **Given:** A four-element array
- **When:** Iterators span the entire array
- **Then:** All four elements are included; `end()` is not dereferenced

### TC-05: Repeated execution produces the same result
- **Given:** The program is deterministic and uses only compile-time constants
- **When:** Run multiple times
- **Then:** Always prints `total=5`; no non-determinism

### TC-06: `total` is `const`-declared, ensuring no post-computation mutation
- **Given:** `const int total = std::accumulate(...)`
- **When:** Any attempt to modify `total` after initialization
- **Then:** Compile-time error; correctness is enforced by the type system

## Edge Cases
- Replacing one `Step{2}` with `Step{0}`: total becomes `3`
- All four steps with `cost = 5`: total becomes `20`
- Swapping the order of steps does not change the total (addition is commutative)
- Using a non-zero initial value in `std::accumulate` shifts all results by that offset

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Copy And Swap Idiom | Scenario 3 | total=5\n"`
- `main` returns `0`
- `flow` is constexpr and unchanged after accumulation
