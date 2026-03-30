# Test Plan: example-safety-loop.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the Time-Triggered Architecture to a safety monitoring loop, where the `TimeTriggeredKernel` allocates the highest-priority time slot to safety checks that must complete within their window. The four `Metric` phases model one safety-loop time slot: `capture` (safety signals sampled), `validate` (safety bounds and redundancy checks), `process` (safety decision and shutdown logic, cost `2`), and `report` (safety status output). The output is labeled `"Time Triggered Architecture | Safety Loop"`.

### What to Test & How
- Phase cost total: assert `total == 5` from `{1,1,2,1}`.
- Safety Loop label: capture stdout and verify it contains `"Time Triggered Architecture | Safety Loop"` — two-word sub-label with space must be verbatim.
- Module name: verify output contains `"module=TimeTriggeredKernel"`.
- Total in output: verify output contains `"total=5"`.
- Array size: confirm `kMetrics` has exactly four entries.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 checks `"Safety Loop"` verbatim with its space. The edge-case note that safety loops have the tightest deadlines in TTA confirms `"process"` at cost `2` represents the shutdown or protective action. TC-01 guards this. TC-03 ensures `TimeTriggeredKernel` is the module identifier rather than a safety-specific class.

## Overview
Demonstrates the Time-Triggered Architecture applied to a safety monitoring loop, where the kernel ensures periodic safety checks execute within their allocated time slots. Accumulates phase costs and prints a labeled summary.

## Unit Under Test
- **File:** `example-safety-loop.cpp`
- **Pattern:** Time Triggered Architecture
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Accumulated cost is five
- **Given:** Metrics `{1, 1, 2, 1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: Safety Loop label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Time Triggered Architecture | Safety Loop"`

### TC-03: Module is TimeTriggeredKernel
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=TimeTriggeredKernel"`

### TC-04: Total of 5 in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: Four phases in kMetrics
- **Given:** Array
- **When:** Size checked
- **Then:** `4`

### TC-06: Exit code zero
- **Given:** Compiled binary
- **When:** Run
- **Then:** `0`

## Edge Cases
- `"Safety Loop"` label has a space; verbatim match required
- Safety loops in TTA systems often have the highest priority time slot; this example models cost only

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Time Triggered Architecture | Safety Loop | total=5 | module=TimeTriggeredKernel`
- Exit code `0`
