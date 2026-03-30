# Test Plan: example-2.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the ISR Deferred Work Pattern (variant 2), using the same four-phase `Metric`/`kMetrics` structure with costs `{1,1,2,1}` as variant 1, differing only in the variant label `"2"` in the output line. The `DeferredQueue` module identifier is unchanged.

### What to Test & How
- Accumulation: assert `total == 5`.
- Variant discriminator: capture stdout and verify it contains `"Isr Deferred Work Pattern | 2"`.
- Module name: verify output contains `"module=DeferredQueue"`.
- Total in output: verify output contains `"total=5"`.
- Array size: confirm `kMetrics` has exactly four entries.
- Exit code `0`.

### How the Test Cases Were Developed
The test structure is isomorphic to variant 1; TC-02 is the sole differentiating assertion checking `| 2 |`. The note that variants differ only in the label motivates keeping TC-01 identical — any arithmetic regression would be caught in both variant test plans. TC-05 checks array size to guard against inadvertent array modification.

## Overview
Demonstrates the ISR Deferred Work Pattern (variant 2) by summing phase costs and printing a labeled total with the DeferredQueue module identifier.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** ISR Deferred Work Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Total equals five
- **Given:** Costs `{1, 1, 2, 1}`
- **When:** Accumulated
- **Then:** `total == 5`

### TC-02: Variant "2" in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Isr Deferred Work Pattern | 2"`

### TC-03: Module is DeferredQueue
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=DeferredQueue"`

### TC-04: Total in output is 5
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: kMetrics size is four
- **Given:** Array
- **When:** Inspected
- **Then:** `4`

### TC-06: Exit code zero
- **Given:** Compiled binary
- **When:** Run
- **Then:** `0`

## Edge Cases
- Variant 2 and variant 1 differ only in the `| 2 |` label

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Isr Deferred Work Pattern | 2 | total=5 | module=DeferredQueue`
- Exit code `0`
