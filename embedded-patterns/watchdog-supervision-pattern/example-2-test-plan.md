# Test Plan: example-2.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the Watchdog Supervision Pattern (variant 2), structurally identical to variant 1 with the same four `Metric` phases and costs `{1,1,2,1}`, differing only in the variant label `"2"`. The `WatchdogSupervisor` module identifier is shared.

### What to Test & How
- Accumulation: assert `total == 5`.
- Variant discriminator: capture stdout and verify it contains `"Watchdog Supervision Pattern | 2"`.
- Module name: verify output contains `"module=WatchdogSupervisor"`.
- Total in output: verify output contains `"total=5"`.
- Array size: confirm `kMetrics` has four entries.
- Exit code `0`.

### How the Test Cases Were Developed
The test structure mirrors variant 1; TC-02 is the sole differentiating assertion checking `| 2 |`. TC-01 applies the same arithmetic assertion as variant 1. TC-05 and TC-06 provide baseline coverage for array integrity and process hygiene.

## Overview
Demonstrates the Watchdog Supervision Pattern (variant 2) by summing phase costs and printing a labeled total with the WatchdogSupervisor module identifier.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** Watchdog Supervision Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Total equals five
- **Given:** Costs `{1, 1, 2, 1}`
- **When:** Accumulated
- **Then:** `total == 5`

### TC-02: Variant "2" in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Watchdog Supervision Pattern | 2"`

### TC-03: Module is WatchdogSupervisor
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=WatchdogSupervisor"`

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
- stdout: `Watchdog Supervision Pattern | 2 | total=5 | module=WatchdogSupervisor`
- Exit code `0`
