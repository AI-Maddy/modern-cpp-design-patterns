# Test Plan: example-1.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the Proxy pattern by positioning the lambda as a read-only proxy that mediates access to each `Step` object's `cost` field. The lambda `[](int sum, const Step& s){ return sum + s.cost; }` interposes between the accumulation algorithm and the `Step` data: `main` never reads `s.cost` directly, the lambda controls all access to the field on the caller's behalf. The `const Step&` parameter enforces that the proxy grants read-only access — no write access to the underlying object is possible.

### What to Test & How
- Verify `total == 5` after the proxy-mediated accumulation over `{Step{1}, Step{1}, Step{2}, Step{1}}` from initial `0`.
- Verify stdout contains `"Proxy Pattern | Scenario 1 | total=5"` (stdout capture).
- Verify the proxy correctly forwards `Step{2}`'s cost of `2` — a non-unit value — to the accumulator.
- Verify `main` does not use direct index-based access (`flow[i]`); all `Step` data access goes through the proxy lambda.
- Verify the proxy enforces read-only access: `const Step&` prevents any write to `s.cost`.
- Testing approach: stdout capture; code inspection that `main` only calls `std::accumulate` without direct element indexing; `const`-access verification.

### How the Test Cases Were Developed
TC-01 establishes the proxy's output value. TC-02 validates the Scenario 1 label. TC-03 targets `Step{2}` as the element whose non-unit cost most clearly tests that the proxy faithfully forwards the value it is given access to — a wrong value here would indicate a proxy interception bug. TC-04 verifies the access-control encapsulation: if `main` accessed `flow` directly, the proxy pattern would be violated — this test derives from reading the code and confirming no direct indexing. TC-05 confirms `const`-only proxy access. TC-06 closes with the exit-code check.

## Overview
Demonstrates the Proxy Pattern (Scenario 1) by using `std::accumulate` as a proxy interface that mediates access to the individual `cost` fields of `Step` objects, aggregating them without exposing iteration internals.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Proxy
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct summation of four Step costs
- **Given:** `constexpr std::array<Step, 4> flow{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` runs with initial `0`
- **Then:** `total` equals `5`

### TC-02: Output line is labeled Proxy Pattern Scenario 1
- **Given:** `total=5`
- **When:** `std::cout` runs
- **Then:** Stdout contains `"Proxy Pattern | Scenario 1 | total=5"`

### TC-03: Proxy (lambda) mediates access to each Step's cost field
- **Given:** Lambda `[](int sum, const Step& s){ return sum + s.cost; }`
- **When:** Called for each element
- **Then:** Each call returns `sum + s.cost` without direct array index manipulation in `main`

### TC-04: Step{2} cost is correctly forwarded through the proxy
- **Given:** One element has `cost=2`
- **When:** Accumulated via lambda
- **Then:** Its contribution of `2` appears in the final total

### TC-05: Lambda enforces const access — read-only proxy
- **Given:** `const Step& s` in lambda
- **When:** Lambda body runs
- **Then:** No writes to `s.cost` are possible

### TC-06: Program exits with code 0
- **Given:** Normal execution
- **When:** `main` returns
- **Then:** Exit code is `0`

## Edge Cases
- An empty array would return the initial value `0`.
- A `Step` with `cost=0` is a no-op addition.
- `constexpr` guarantees immutability of the data array at runtime.

## Expected Outputs / Assertions
- Stdout line: `"Proxy Pattern | Scenario 1 | total=5"`
- `total == 5`
- Return value of `main` is `0`
