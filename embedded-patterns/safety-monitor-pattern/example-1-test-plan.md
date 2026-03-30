# Test Plan: example-1.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the Safety Monitor Pattern (variant 1) with a four-phase `constexpr kMetrics` array: `capture` (system state sampled), `validate` (safety bounds check, this is the core safety function), `process` (reaction decision and logging, cost `2` reflecting validation overhead), and `report` (safety status published). The output is tagged `"Safety Monitor Pattern | 1"` with the `SafetyMonitor` module identifier.

### What to Test & How
- Cost accumulation: assert `total == 5` from `{1,1,2,1}`.
- Variant label: capture stdout and verify it contains `"Safety Monitor Pattern | 1"`.
- Module name: verify output contains `"module=SafetyMonitor"`.
- Total field: verify output contains `"total=5"`.
- Array size: confirm `kMetrics` has four entries.
- Exit code `0`.

### How the Test Cases Were Developed
TC-01 guards the arithmetic; the edge-case note that `"process"` at cost `2` reflects heavier validation overhead directly motivates the explicit total assertion. TC-03 confirms `SafetyMonitor` as the module — not `DebounceFilter` or another validation class. TC-02 distinguishes variant 1 from variant 2. TC-05 verifies array size since safety monitors must not have unexpected phases added.

## Overview
Demonstrates the Safety Monitor Pattern (variant 1) by accumulating processing phase costs and printing a labeled total with the `SafetyMonitor` module identifier.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Safety Monitor Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Total is five
- **Given:** Costs `{1, 1, 2, 1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: Variant "1" in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Safety Monitor Pattern | 1"`

### TC-03: Module is SafetyMonitor
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=SafetyMonitor"`

### TC-04: Total printed is 5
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
- Safety monitor cost model: `"process"` at `2` reflects heavier validation overhead

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Safety Monitor Pattern | 1 | total=5 | module=SafetyMonitor`
- Exit code `0`
