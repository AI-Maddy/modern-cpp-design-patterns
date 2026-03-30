# Test Plan: example-2.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the Time-Triggered Architecture (variant 2), using the same four-phase `Metric`/`kMetrics` structure with costs `{1,1,2,1}` as variant 1, differing only in the variant label `"2"`. The `TimeTriggeredKernel` module identifier is shared.

### What to Test & How
- Accumulation: assert `total == 5`.
- Variant discriminator: capture stdout and verify it contains `"Time Triggered Architecture | 2"`.
- Module name: verify output contains `"module=TimeTriggeredKernel"`.
- Total in output: verify output contains `"total=5"`.
- Array size: confirm `kMetrics` has four entries.
- Exit code `0`.

### How the Test Cases Were Developed
The test structure mirrors variant 1; TC-02 is the sole differentiating assertion checking `| 2 |`. The three-word pattern name `"Time Triggered Architecture"` applies equally and both TC-02 assertions must include all three words. TC-01 and TC-05 apply identical arithmetic and array integrity coverage as variant 1.

## Overview
Demonstrates the Time-Triggered Architecture (variant 2) by summing phase costs and printing a labeled total with the TimeTriggeredKernel module identifier.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** Time Triggered Architecture
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Total equals five
- **Given:** Costs `{1, 1, 2, 1}`
- **When:** Accumulated
- **Then:** `total == 5`

### TC-02: Variant "2" in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Time Triggered Architecture | 2"`

### TC-03: Module is TimeTriggeredKernel
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=TimeTriggeredKernel"`

### TC-04: Total of 5 in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: kMetrics has four entries
- **Given:** Array
- **When:** Inspected
- **Then:** `4`

### TC-06: Exit code zero
- **Given:** Compiled binary
- **When:** Run
- **Then:** `0`

## Edge Cases
- Variants 1 and 2 differ only in the label digit

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Time Triggered Architecture | 2 | total=5 | module=TimeTriggeredKernel`
- Exit code `0`
