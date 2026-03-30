# Test Plan: example-2.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the Event Queue Pattern (variant 2), using the same four-phase `Metric`/`kMetrics` structure with costs `{1,1,2,1}` as variant 1, differing only in the variant label `"2"` embedded in the output line. The `EventQueue` module identifier is unchanged, confirming the same queue dispatch class is used.

### What to Test & How
- Accumulation: assert `total == 5`.
- Variant discriminator: capture stdout and verify it contains `"Event Queue Pattern | 2"`.
- Module name: verify output contains `"module=EventQueue"`.
- Total field: verify output contains `"total=5"`.
- Array size: confirm `kMetrics` has four entries.
- Exit code `0`.

### How the Test Cases Were Developed
The test structure is isomorphic to variant 1. TC-02 is the sole differentiating case, asserting `| 2 |`. The note that variants 1 and 2 produce identical output except for the label digit directly motivated checking for `"2"` specifically rather than just checking that the output contains `"Event Queue Pattern"`. TC-01 and TC-05 provide arithmetic and array integrity coverage shared with variant 1.

## Overview
Demonstrates the Event Queue Pattern (variant 2) by accumulating phase costs and printing a labeled total with the EventQueue module identifier.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** Event Queue Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Total equals five
- **Given:** Costs `{1, 1, 2, 1}`
- **When:** Accumulated
- **Then:** `total == 5`

### TC-02: Variant "2" in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Event Queue Pattern | 2"`

### TC-03: Module is EventQueue
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=EventQueue"`

### TC-04: Total is 5 in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: kMetrics has four entries
- **Given:** Array
- **When:** Size inspected
- **Then:** `4`

### TC-06: Exit code zero
- **Given:** Compiled binary
- **When:** Run
- **Then:** `0`

## Edge Cases
- Variant 2 and variant 1 produce identical output except for the label digit

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Event Queue Pattern | 2 | total=5 | module=EventQueue`
- Exit code `0`
