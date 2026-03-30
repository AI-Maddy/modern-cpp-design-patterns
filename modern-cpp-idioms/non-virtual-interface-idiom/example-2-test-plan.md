# Test Plan: example-2

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 2 of the NVI idiom context with the same `Step`-accumulation pipeline as Scenario 1, labelled `"Scenario 2"`. The lambda has an empty capture list `[]` and can therefore be converted to a plain function pointer — a property that reinforces the NVI principle of a well-defined, non-capturing interface. The partial sums progress `0→1→2→4→5` as each `Step` is processed left-to-right.

### What to Test & How
- Assert `total == 5` for costs `{1, 1, 2, 1}` with initial value `0` (in-process value check).
- Capture stdout and assert the exact string `"Non Virtual Interface Idiom | Scenario 2 | total=5"` (stdout capture).
- Verify the lambda's empty capture list: the closure can be used as a function pointer (code-inspection property).
- Trace the four sequential partial sums `0→1→2→4→5` to confirm left-to-right traversal order.
- Confirm the output format includes exact pipe separators and spacing as in `"Non Virtual Interface Idiom | Scenario 2 | total=5"`.

### How the Test Cases Were Developed
TC-01 is the canonical correctness case. TC-02 validates the Scenario 2 label. TC-03 probes the empty-capture property of the lambda, which is the key interface-purity concern. TC-04 traces sequential partial sums to provide step-level visibility. TC-05 confirms `<numeric>` header inclusion and TC-06 verifies the exact punctuation of the output format.

## Overview
Demonstrates Scenario 2 of the NVI idiom using the Step-cost accumulation pipeline with a scenario-labeled stdout output.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** Non-Virtual Interface (NVI) Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Accumulated total is 5
- **Given:** `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** `std::accumulate` from initial `0`
- **Then:** `total == 5`

### TC-02: Scenario 2 label correct in stdout
- **Given:** Successful execution
- **When:** cout line printed
- **Then:** `"Non Virtual Interface Idiom | Scenario 2 | total=5\n"`

### TC-03: Lambda closure has empty capture
- **Given:** `[](int sum, const Step& s)` lambda definition
- **When:** Inspected
- **Then:** No captured variables; lambda can be used as a function pointer

### TC-04: Accumulate traverses in forward order
- **Given:** Steps `{1, 1, 2, 1}`
- **When:** Processed left to right
- **Then:** Partial sums `0→1→2→4→5`

### TC-05: `std::accumulate` is used from `<numeric>` header
- **Given:** `#include <numeric>` present
- **When:** Compiled
- **Then:** No linker errors; `std::accumulate` symbol resolved

### TC-06: Output includes exact spacing and punctuation
- **Given:** Format string `"Non Virtual Interface Idiom | Scenario 2 | total="`
- **When:** Printed
- **Then:** Pipes `|` and spaces match expected format exactly

## Edge Cases
- All costs `0`: total is `0`
- Single element with cost `5`: total is `5`
- Costs exceeding `INT_MAX` in total: overflow (UB)
- `Step::cost` accessed on a default-constructed `Step` (no explicit init): value is indeterminate

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Non Virtual Interface Idiom | Scenario 2 | total=5\n"`
- `main` returns `0`
