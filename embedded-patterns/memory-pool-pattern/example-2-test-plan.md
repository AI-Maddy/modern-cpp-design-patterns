# Test Plan: example-2.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the Memory Pool Pattern (variant 2), using the same four-phase `Metric`/`kMetrics` structure with costs `{1,1,2,1}` as variant 1, differing only in the variant label `"2"` in the output line. The `MemoryPool` module identifier is shared across both variants.

### What to Test & How
- Accumulation: assert `total == 5`.
- Variant discriminator: capture stdout and verify it contains `"Memory Pool Pattern | 2"`.
- Module name: verify output contains `"module=MemoryPool"`.
- Total in output: verify output contains `"total=5"`.
- Array size: confirm `kMetrics` has exactly four entries.
- Exit code `0`.

### How the Test Cases Were Developed
The test structure is isomorphic to variant 1; TC-02 is the sole differentiating assertion checking `| 2 |`. The note that variants are identical except the label motivates keeping TC-01 as the same arithmetic assertion. TC-05 checks array size as a proxy for array integrity shared with variant 1.

## Overview
Demonstrates the Memory Pool Pattern (variant 2) by summing phase costs and printing a labeled total with the MemoryPool module identifier.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** Memory Pool Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Total equals five
- **Given:** Costs `{1, 1, 2, 1}`
- **When:** Accumulated
- **Then:** `total == 5`

### TC-02: Variant "2" in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Memory Pool Pattern | 2"`

### TC-03: Module is MemoryPool
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=MemoryPool"`

### TC-04: Correct total in output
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
- Variant 2 and variant 1 are identical except for the label

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Memory Pool Pattern | 2 | total=5 | module=MemoryPool`
- Exit code `0`
