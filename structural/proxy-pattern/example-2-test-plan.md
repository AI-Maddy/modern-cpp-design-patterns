# Test Plan: example-2.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the Proxy pattern's encapsulation role: `main` does not use `flow[i]` direct index access, and the lambda proxy is the sole intermediary through which `Step::cost` values are retrieved. The proxy hides the iteration mechanism entirely — `main` sees only the final aggregate `5`, not the individual element accesses. The initial accumulator `0` is the proxy's starting point before any guarded access occurs.

### What to Test & How
- Verify `total == 5` for `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial `0` through the proxy.
- Verify stdout emits `"Proxy Pattern | Scenario 2 | total=5"` (stdout capture).
- Verify the proxy hides direct `flow[i]` index access — `main` delegates all element reads to the lambda.
- Verify the initial accumulator `0` means the first proxy-mediated access produces `0 + 1 = 1`.
- Verify the Scenario 2 label distinguishes this output from Scenario 1.
- Testing approach: stdout capture; code-inspection confirmation that no `flow[i]` appears in `main`; first-access value check.

### How the Test Cases Were Developed
TC-01 pins the proxy-mediated total. TC-02 validates the Scenario 2 label. TC-03 tests the access-control encapsulation property — the defining Proxy characteristic — by confirming `main` never reads `flow` elements by index. TC-04 checks the initial-value boundary: `0 + 1 = 1` is the first proxy-mediated result, confirming correct initialization before any protected access. TC-05 validates label uniqueness within the proxy example series. TC-06 closes with exit-code verification.

## Overview
Demonstrates the Proxy Pattern (Scenario 2) by using `std::accumulate` to proxy access to individual `Step::cost` fields and aggregate them into a total.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** Proxy
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct summation of four Step costs
- **Given:** `constexpr std::array<Step, 4> flow{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` runs
- **Then:** `total` equals `5`

### TC-02: Output line is labeled Scenario 2
- **Given:** `total=5`
- **When:** `std::cout` runs
- **Then:** Stdout contains `"Proxy Pattern | Scenario 2 | total=5"`

### TC-03: Proxy hides direct index-based access from main
- **Given:** `main` does not use `flow[i]` directly
- **When:** `std::accumulate` iterates
- **Then:** Iteration is fully encapsulated in the algorithm

### TC-04: Initial accumulator is 0
- **Given:** Third `std::accumulate` argument is `0`
- **When:** First lambda invocation
- **Then:** First partial sum is `0 + 1 = 1`

### TC-05: Scenario 2 output is distinct from Scenario 1
- **Given:** Both scenarios share identical arrays and logic
- **When:** Scenario 2 runs
- **Then:** Output contains `"Scenario 2"` not `"Scenario 1"`

### TC-06: Program exits normally
- **Given:** No errors
- **When:** `main` returns `0`
- **Then:** Exit code is `0`

## Edge Cases
- Negative costs reduce the total; the proxy does not filter them.
- The proxy (lambda) cannot be used to observe the array beyond the element it receives.
- `constexpr` array prevents any proxy-level mutation.

## Expected Outputs / Assertions
- Stdout line: `"Proxy Pattern | Scenario 2 | total=5"`
- `total == 5`
- Return value of `main` is `0`
