# Test Plan: example-1.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the Time-Triggered Architecture (variant 1) with a four-phase `constexpr kMetrics` array modeling one scheduled time slot: `capture` (inputs sampled at time slot start), `validate` (timing constraints checked), `process` (task body execution, cost `2`), and `report` (outputs posted at slot end). The output is tagged `"Time Triggered Architecture | 1"` with the `TimeTriggeredKernel` module identifier.

### What to Test & How
- Cost accumulation: assert `total == 5` from `{1,1,2,1}`.
- Variant label: capture stdout and verify it contains `"Time Triggered Architecture | 1"`.
- Module name: verify output contains `"module=TimeTriggeredKernel"`.
- Total field: verify output contains `"total=5"`.
- Array size: confirm `kMetrics` has exactly four entries.
- Exit code `0`.

### How the Test Cases Were Developed
The edge-case note that the pattern name is `"Time Triggered Architecture"` (three words) directly motivated TC-02: the three-word prefix must appear verbatim with both spaces. TC-01 guards arithmetic with `"process"` at cost `2`. TC-03 confirms `TimeTriggeredKernel` is the module identifier. TC-05 guards array size since TTA schedulers might tempt adding a `"schedule"` phase.

## Overview
Demonstrates the Time-Triggered Architecture (variant 1) by accumulating processing phase costs and printing a labeled total with the `TimeTriggeredKernel` module identifier.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Time Triggered Architecture
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Total is five
- **Given:** Costs `{1, 1, 2, 1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: Variant "1" in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Time Triggered Architecture | 1"`

### TC-03: Module is TimeTriggeredKernel
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=TimeTriggeredKernel"`

### TC-04: Printed total is 5
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: Four phases in kMetrics
- **Given:** Array
- **When:** Inspected
- **Then:** `4` entries

### TC-06: Exit code zero
- **Given:** Compiled binary
- **When:** Run
- **Then:** `0`

## Edge Cases
- Pattern name is `"Time Triggered Architecture"` (three words); must appear verbatim

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Time Triggered Architecture | 1 | total=5 | module=TimeTriggeredKernel`
- Exit code `0`
