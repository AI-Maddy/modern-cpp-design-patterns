# Test Plan: example-2.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the Circular Buffer Pattern (variant 2) using the same four-phase `Metric`/`kMetrics` structure as variant 1 with costs `{1,1,2,1}`, differing only in the variant label (`"2"` vs `"1"`) embedded in the output line. The `RingBuffer` module name is consistent across both variants, signalling that the same buffer class underlies both use-case scenarios.

### What to Test & How
- Accumulation: assert `total == 5`.
- Variant discriminator: capture stdout and verify it contains `"Circular Buffer Pattern | 2"` — specifically checking the `| 2 |` token to distinguish from variant 1.
- Module field: verify output contains `"module=RingBuffer"`.
- Total field: verify output contains `"total=5"`.
- Array size: confirm `kMetrics` has exactly four entries.
- Exit code `0`.

### How the Test Cases Were Developed
The test structure mirrors variant 1's test plan because the code paths are identical. TC-02 is the sole differentiating case: it asserts the `| 2 |` label, catching the error where variant-1 code is reused without updating the label constant. TC-01 guards the arithmetic (both variants must yield `total=5`), and TC-05 guards array integrity. The no-heap-allocation note motivates TC-06: if no destructor side-effects are present, the binary should exit cleanly without runtime errors.

## Overview
Demonstrates the Circular Buffer Pattern (variant 2) by accumulating phase costs and printing a labeled summary with the RingBuffer module identifier.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** Circular Buffer Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Total equals five
- **Given:** Four phase costs `{1, 1, 2, 1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: Output contains variant "2" label
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Circular Buffer Pattern | 2"`

### TC-03: Output contains module=RingBuffer
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=RingBuffer"`

### TC-04: Output total is correct
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: kMetrics has exactly four entries
- **Given:** Compile-time `kMetrics`
- **When:** Array size inspected
- **Then:** Size is `4`

### TC-06: Exit code is zero
- **Given:** Compiled binary
- **When:** Run to completion
- **Then:** Returns `0`

## Edge Cases
- Variant 2 and variant 1 differ only in the label; both must produce `total=5`
- No heap allocation; no destructor side-effects

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Circular Buffer Pattern | 2 | total=5 | module=RingBuffer`
- Exit code `0`
