# Test Plan: example-2.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the Debouncing Pattern (variant 2), structurally identical to variant 1 — the same four `Metric` phases with costs `{1,1,2,1}` — but with the variant discriminator `"2"` in the output line. The `DebounceFilter` module identifier is shared across both variants, indicating the same filter class is used in both scenarios. The only observable difference is the `| 2 |` token in stdout.

### What to Test & How
- Accumulation: assert `total == 5`.
- Variant discriminator: capture stdout and verify it contains `"Debouncing Pattern | 2"` (not `"| 1"`).
- Module name: verify output contains `"module=DebounceFilter"`.
- Total in output: verify output contains `"total=5"`.
- Array size: confirm `kMetrics` has exactly four entries.
- Exit code `0`.

### How the Test Cases Were Developed
The test cases are structurally isomorphic to variant 1 since the code is identical except for the label constant. TC-02 is the critical differentiating case — asserting `| 2 |` rather than `| 1 |` — to catch the scenario where variant-2 code is a copy of variant-1 without the label being updated. The note about no runtime state confirms that the program is entirely deterministic and TC-01's assertion of `total==5` should hold on any conforming C++17 platform.

## Overview
Demonstrates the Debouncing Pattern (variant 2) by summing phase costs and printing a labeled summary with the DebounceFilter module identifier.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** Debouncing Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Total equals five
- **Given:** Costs `{1, 1, 2, 1}`
- **When:** Accumulated
- **Then:** `total == 5`

### TC-02: Variant "2" in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Debouncing Pattern | 2"`

### TC-03: Module is DebounceFilter
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=DebounceFilter"`

### TC-04: Total printed is 5
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: Array size is four
- **Given:** `kMetrics`
- **When:** Size inspected
- **Then:** Four entries

### TC-06: Clean exit
- **Given:** Compiled binary
- **When:** Run
- **Then:** Exit code `0`

## Edge Cases
- Variant 2 and variant 1 are identical except for the label; both must yield `total=5`
- No runtime state; entirely deterministic output

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Debouncing Pattern | 2 | total=5 | module=DebounceFilter`
- Exit code `0`
