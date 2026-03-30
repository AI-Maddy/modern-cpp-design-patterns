# Test Plan: example-2.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the Driver Template Pattern (variant 2), using the same four-phase `Metric`/`kMetrics` structure with costs `{1,1,2,1}` as variant 1, differing only in the variant label `"2"` in the output line. The `DriverTemplate` module identifier is unchanged, confirming the same driver lifecycle class is tested in both scenarios.

### What to Test & How
- Accumulation: assert `total == 5`.
- Variant discriminator: capture stdout and verify it contains `"Driver Template Pattern | 2"`.
- Module name: verify output contains `"module=DriverTemplate"`.
- Total in output: verify output contains `"total=5"`.
- Array size: confirm `kMetrics` has exactly four entries.
- Exit code `0`.

### How the Test Cases Were Developed
The test structure is isomorphic to variant 1 since the code is structurally identical. TC-02 is the sole differentiating assertion, checking `| 2 |` rather than `| 1 |`. TC-01 ensures the arithmetic is correct in both variants — any shared `kMetrics` initialization change would affect both, and either variant's test plan would catch it. TC-05 and TC-06 provide baseline sanity.

## Overview
Demonstrates the Driver Template Pattern (variant 2) by accumulating phase costs and printing a labeled summary with the DriverTemplate module identifier.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** Driver Template Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Accumulated total is five
- **Given:** Costs `{1, 1, 2, 1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: Variant "2" in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Driver Template Pattern | 2"`

### TC-03: Module label is DriverTemplate
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=DriverTemplate"`

### TC-04: Correct total in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: kMetrics has four entries
- **Given:** Array
- **When:** Size inspected
- **Then:** `4`

### TC-06: Clean exit
- **Given:** Compiled binary
- **When:** Run
- **Then:** Exit code `0`

## Edge Cases
- Variant 2 vs variant 1 differ only in label

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Driver Template Pattern | 2 | total=5 | module=DriverTemplate`
- Exit code `0`
