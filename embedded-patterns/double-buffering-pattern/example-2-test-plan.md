# Test Plan: example-2.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the Double Buffering Pattern (variant 2), using the same four-phase `Metric`/`kMetrics` structure as variant 1 with costs `{1,1,2,1}`, differing only in the variant label (`"2"` vs `"1"`) in the output line. The `DoubleBuffer` module identifier is unchanged, confirming the same buffer-swap class underlies both variants.

### What to Test & How
- Accumulation: assert `total == 5`.
- Variant discriminator: capture stdout and verify it contains `"Double Buffering Pattern | 2"`.
- Module name: verify output contains `"module=DoubleBuffer"`.
- Total in output: verify output contains `"total=5"`.
- Array size: confirm `kMetrics` has exactly four entries.
- Exit code `0`.

### How the Test Cases Were Developed
The test structure mirrors variant 1 exactly, as the code paths are identical. TC-02 is the sole differentiating case, checking `| 2 |` instead of `| 1 |`. No heap allocation and no destructor side-effects mean TC-06 (clean exit) is low-risk but confirms the binary terminates normally without triggering static-destructor issues that can arise with global `constexpr` data.

## Overview
Demonstrates the Double Buffering Pattern (variant 2) by accumulating phase costs and printing a labeled total with the DoubleBuffer module identifier.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** Double Buffering Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Total is five
- **Given:** Costs `{1, 1, 2, 1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: Variant "2" in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Double Buffering Pattern | 2"`

### TC-03: Module is DoubleBuffer
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=DoubleBuffer"`

### TC-04: Printed total is correct
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: kMetrics has four entries
- **Given:** Array
- **When:** Size checked
- **Then:** `4`

### TC-06: Exit code zero
- **Given:** Compiled binary
- **When:** Run
- **Then:** `0`

## Edge Cases
- Variant 2 differs from variant 1 only in the label `"2"` vs `"1"`

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Double Buffering Pattern | 2 | total=5 | module=DoubleBuffer`
- Exit code `0`
