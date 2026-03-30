# Test Plan: example-5.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
Scenario 5 is the final Singleton example: the single `std::accumulate` call over a `constexpr` four-element `Step` array completes the series, producing the total under the "Scenario 5" label. As the closing scenario, this file validates the invariant that all five singleton examples share the same product structure and cost input, yielding identical `total=5` outputs that differ only in their scenario label — demonstrating that the singleton's internal state (the product catalogue) is consistent and unaffected by which concrete scenario label wraps it.

### What to Test & How
- Accumulation total: assert `std::accumulate` over `{1, 1, 2, 1}` from seed `0` returns `5`.
- Output format: assert stdout matches exactly `Singleton Pattern | Scenario 5 | total=5`.
- Cross-scenario total invariance: run all five singleton examples and confirm every output line contains `total=5`.
- Lambda statelessness: call the lambda and assert it does not modify any variable outside its own return expression.
- Scenario 5 as the final example: enumerate `example-*.cpp` files in the directory and confirm `example-5.cpp` is the highest-numbered.
- Non-hang: assert the program terminates within a 5-second timeout.

### How the Test Cases Were Developed
TC-01 and TC-02 are the direct regression cases from `main`. TC-03 runs all five scenarios to enforce the series-wide total invariant — any accidental change to a cost array in this file would break this cross-scenario comparison. TC-04 verifies lambda statelessness, which is the property that makes the singleton's single accumulation pass reproducible without side effects. TC-05 confirms that Scenario 5 is the terminal example in the directory, enforcing the completeness of the five-scenario set. TC-06 checks termination within a timeout to guard against any accidental infinite loop or blocking operation introduced during refactoring.

## Overview
Demonstrates the Singleton pattern (Scenario 5) — the final example in the singleton series — by accumulating the `cost` fields of a four-element `Step` array via `std::accumulate` and printing the labeled total. The "Scenario 5" label completes the five-scenario set.

## Unit Under Test
- **File:** `example-5.cpp`
- **Pattern:** Singleton
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Default input totals to 5
- **Given:** `constexpr` array `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` with initial `0`
- **Then:** `total` equals `5`

### TC-02: Output label is "Scenario 5"
- **Given:** Unmodified program
- **When:** `main` runs
- **Then:** Stdout is `Singleton Pattern | Scenario 5 | total=5`

### TC-03: All five singleton scenarios share the same total value
- **Given:** All five singleton example programs compiled and run
- **When:** Their `total=` values in output are compared
- **Then:** All five output `total=5` — only the scenario digit differs

### TC-04: Lambda is stateless — calling it does not change any external variable
- **Given:** Lambda `[](int sum, const Step& s){ return sum + s.cost; }`
- **When:** Invoked inside `std::accumulate`
- **Then:** Only the local return value changes; the source array and initial value are unchanged

### TC-05: "Scenario 5" is the final singleton scenario — no higher scenario number exists
- **Given:** All `example-*.cpp` files in the `singleton-pattern` directory
- **When:** They are enumerated by filename
- **Then:** `example-5.cpp` is the highest-numbered; `example-6.cpp` does not exist

### TC-06: Program does not hang or loop indefinitely
- **Given:** The four-element `constexpr` array and a single `std::accumulate` call
- **When:** Execution times out after 5 seconds
- **Then:** Program completes well within the timeout

## Edge Cases
- All costs zero — total is `0`; output line still printed
- Single-element array — `std::accumulate` over a range of size 1
- Negative cost value — correct signed arithmetic
- Overflow risk: costs near `INT_MAX / 4` — four elements could sum to overflow; document risk
- `constexpr` context: the full accumulation could be a `constexpr` expression given a `constexpr` lambda

## Expected Outputs / Assertions
- Program exits with return code `0`
- Stdout contains exactly: `Singleton Pattern | Scenario 5 | total=5`
- `total` equals `5` for the `{1, 1, 2, 1}` input array
