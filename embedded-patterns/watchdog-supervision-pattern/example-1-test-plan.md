# Test Plan: example-1.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the Watchdog Supervision Pattern (variant 1) with a four-phase `constexpr kMetrics` array: `capture` (supervised entity state sampled), `validate` (liveness check), `process` (kick registration and window update, cost `2`), and `report` (supervision status published). The output is tagged `"Watchdog Supervision Pattern | 1"` with the `WatchdogSupervisor` module identifier.

### What to Test & How
- Cost accumulation: assert `total == 5` from `{1,1,2,1}`.
- Variant label: capture stdout and verify it contains `"Watchdog Supervision Pattern | 1"`.
- Module name: verify output contains `"module=WatchdogSupervisor"`.
- Total field: verify output contains `"total=5"`.
- Array size: confirm `kMetrics` has exactly four entries.
- Exit code `0`.

### How the Test Cases Were Developed
TC-01 guards the arithmetic with `"process"` at cost `2` representing kick registration and window management. The edge-case note that the full pattern name `"Watchdog Supervision Pattern"` must appear verbatim directly motivated TC-02's exact substring match. TC-03 confirms `WatchdogSupervisor` as the module — not `SafetyMonitor` or `TaskContract`. TC-05 guards array size.

## Overview
Demonstrates the Watchdog Supervision Pattern (variant 1) by accumulating processing phase costs and printing a labeled total with the `WatchdogSupervisor` module identifier.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Watchdog Supervision Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Total is five
- **Given:** Costs `{1, 1, 2, 1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: Variant "1" in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Watchdog Supervision Pattern | 1"`

### TC-03: Module is WatchdogSupervisor
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=WatchdogSupervisor"`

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
- Pattern name uses `"Watchdog Supervision Pattern"`; must appear verbatim

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Watchdog Supervision Pattern | 1 | total=5 | module=WatchdogSupervisor`
- Exit code `0`
