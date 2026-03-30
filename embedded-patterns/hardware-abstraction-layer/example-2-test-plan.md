# Test Plan: example-2.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the Hardware Abstraction Layer pattern (variant 2), structurally identical to variant 1 with the same four `Metric` phases and costs `{1,1,2,1}`, differing only in the variant label `"2"` in the output line. The `HalAdapter` module identifier is shared across both variants.

### What to Test & How
- Accumulation: assert `total == 5`.
- Variant discriminator: capture stdout and verify it contains `"Hardware Abstraction Layer | 2"`.
- Module name: verify output contains `"module=HalAdapter"`.
- Total in output: verify output contains `"total=5"`.
- Array size: confirm `kMetrics` has exactly four entries.
- Exit code `0`.

### How the Test Cases Were Developed
The test structure is isomorphic to variant 1; TC-02 is the sole differentiating case checking `| 2 |`. The edge-case note that both variants must yield identical totals confirms that TC-01 applies equally to both. TC-05 checks array size rather than membership because variant 2 shares the same `kMetrics` content — any array modification would be equally visible in variant 1's tests.

## Overview
Demonstrates the Hardware Abstraction Layer pattern (variant 2) by accumulating phase costs and printing a labeled total with the HalAdapter module identifier.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** Hardware Abstraction Layer
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Total is five
- **Given:** Costs `{1, 1, 2, 1}`
- **When:** Accumulated
- **Then:** `total == 5`

### TC-02: Variant "2" in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Hardware Abstraction Layer | 2"`

### TC-03: Module label is HalAdapter
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=HalAdapter"`

### TC-04: Total printed is correct
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: kMetrics size is four
- **Given:** Array
- **When:** Inspected
- **Then:** `4`

### TC-06: Clean exit
- **Given:** Compiled binary
- **When:** Run
- **Then:** Exit code `0`

## Edge Cases
- Variants 1 and 2 differ only in the label digit; both must yield identical total

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Hardware Abstraction Layer | 2 | total=5 | module=HalAdapter`
- Exit code `0`
