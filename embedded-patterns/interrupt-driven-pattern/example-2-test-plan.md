# Test Plan: example-2.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the Interrupt Driven Pattern (variant 2), structurally identical to variant 1 with the same four `Metric` phases and costs `{1,1,2,1}`, differing only in the variant label `"2"`. The `InterruptChannel` module identifier is shared across both variants.

### What to Test & How
- Accumulation: assert `total == 5`.
- Variant discriminator: capture stdout and verify it contains `"Interrupt Driven Pattern | 2"`.
- Module name: verify output contains `"module=InterruptChannel"`.
- Total in output: verify output contains `"total=5"`.
- Array size: confirm `kMetrics` has four entries.
- Exit code `0`.

### How the Test Cases Were Developed
The test structure is isomorphic to variant 1; TC-02 is the sole differentiating assertion checking `| 2 |`. The note that variants are identical except the label digit confirms TC-01's arithmetic assertion applies identically. TC-05 and TC-06 cover array integrity and process hygiene.

## Overview
Demonstrates the Interrupt Driven Pattern (variant 2) by summing phase costs and printing a labeled total with the InterruptChannel module identifier.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** Interrupt Driven Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Total equals five
- **Given:** Costs `{1, 1, 2, 1}`
- **When:** Accumulated
- **Then:** `total == 5`

### TC-02: Variant "2" in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Interrupt Driven Pattern | 2"`

### TC-03: Module is InterruptChannel
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=InterruptChannel"`

### TC-04: Total of 5 printed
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
- Variants 1 and 2 are identical except for the label digit

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Interrupt Driven Pattern | 2 | total=5 | module=InterruptChannel`
- Exit code `0`
