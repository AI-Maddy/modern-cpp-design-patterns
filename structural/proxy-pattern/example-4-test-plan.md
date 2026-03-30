# Test Plan: example-4.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the Proxy pattern by framing the lambda as the sole code that touches `Step` field data on behalf of `main`. `main` passes the collection to `std::accumulate` but never reads any `Step::cost` value directly — the lambda proxy mediates every field access. The manual cross-check `1+1+2+1=5` provides an independent verification that the proxy is faithfully forwarding the correct field values rather than substituting or transforming them.

### What to Test & How
- Verify `total == 5` for `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial `0`.
- Verify stdout emits `"Proxy Pattern | Scenario 4 | total=5"` (stdout capture).
- Verify manual cross-check: `1+1+2+1=5` by hand, confirming the proxy forwards the correct cost values.
- Verify `main` accesses no `flow` element directly — all `cost` reads go through the lambda proxy.
- Verify the `"Scenario 4"` label distinguishes this output from Scenarios 1–3.
- Testing approach: stdout capture; manual arithmetic cross-check; code-inspection confirming no direct element indexing in `main`.

### How the Test Cases Were Developed
TC-01 pins the proxy-mediated total. TC-02 validates the Scenario 4 label. TC-03 provides the manual-arithmetic cross-check: by computing `1+1+2+1=5` independently of the code, a discrepancy would indicate the proxy is forwarding wrong values. TC-04 formalizes the access-control property: `main` must not bypass the proxy — this was derived from reading `main` and confirming the only `flow`-related call is `std::accumulate`. TC-05 validates label uniqueness. TC-06 closes with exit-code verification.

## Overview
Demonstrates the Proxy Pattern (Scenario 4) by using `std::accumulate` to proxy access to individual `Step::cost` fields and aggregate them into a total.

## Unit Under Test
- **File:** `example-4.cpp`
- **Pattern:** Proxy
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct summation of four Step costs
- **Given:** `constexpr std::array<Step, 4> flow{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` runs with initial `0`
- **Then:** `total` equals `5`

### TC-02: Output line is labeled Scenario 4
- **Given:** `total=5`
- **When:** `std::cout` runs
- **Then:** Stdout contains `"Proxy Pattern | Scenario 4 | total=5"`

### TC-03: Total is consistent with manual addition
- **Given:** `1 + 1 + 2 + 1 = 5` by hand
- **When:** `std::accumulate` executes
- **Then:** `total == 5` matches the manual calculation

### TC-04: Lambda is the only code that touches Step data
- **Given:** `main` never accesses `flow` elements directly by index
- **When:** Program runs
- **Then:** All `cost` reads go through the lambda proxy

### TC-05: Scenario 4 label distinguishes from Scenarios 1–3
- **Given:** Scenarios 1–5 share identical logic
- **When:** Scenario 4 runs
- **Then:** Output uniquely contains `"Scenario 4"`

### TC-06: Program exits with code 0
- **Given:** Normal execution
- **When:** `main` returns
- **Then:** Exit code is `0`

## Edge Cases
- If `std::accumulate` were given `flow.end()` as both iterators, it would return `0`.
- The proxy lambda cannot throw; all operations are noexcept for small `int` values.
- Using `long long` as the initial value instead of `0` would widen the result type.

## Expected Outputs / Assertions
- Stdout line: `"Proxy Pattern | Scenario 4 | total=5"`
- `total == 5`
- Return value of `main` is `0`
