# Test Plan: example-scheduler.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the Time-Triggered Architecture to a time-slot scheduler, where the `TimeTriggeredKernel` dispatches tasks at fixed time offsets within a repeating cycle using a static schedule table. The four `Metric` phases model the scheduler overhead per cycle: `capture` (timer interrupt received, slot identified), `validate` (slot offset and task registration check), `process` (task dispatch and execution, cost `2`), and `report` (slot completion logged). The output is labeled `"Time Triggered Architecture | Scheduler"`.

### What to Test & How
- Phase cost sum: assert `total == 5` from `{1,1,2,1}`.
- Scheduler label: capture stdout and verify it contains `"Time Triggered Architecture | Scheduler"` — Title-case single-word sub-label.
- Module name: verify output contains `"module=TimeTriggeredKernel"`.
- Total in output: verify output contains `"total=5"`.
- Phase membership: confirm all four phase names are present.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 checks `"Scheduler"` in Title-case; the edge-case note explicitly confirms Title-case is required. TC-01 guards the cost arithmetic. The edge-case note about a static schedule table confirms `"process"` at cost `2` represents the task dispatch from a compile-time table. TC-03 ensures `TimeTriggeredKernel` is the module — not `RtosScheduler` or a similar RTOS class.

## Overview
Demonstrates the Time-Triggered Architecture applied to a time-slot scheduler, where tasks are dispatched at fixed time offsets within a repeating cycle. Accumulates phase costs and prints a labeled summary.

## Unit Under Test
- **File:** `example-scheduler.cpp`
- **Pattern:** Time Triggered Architecture
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Phase cost sum is five
- **Given:** Metrics `{capture=1, validate=1, process=2, report=1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: Scheduler label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Time Triggered Architecture | Scheduler"`

### TC-03: Module is TimeTriggeredKernel
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=TimeTriggeredKernel"`

### TC-04: Printed total is 5
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: All phases present
- **Given:** `kMetrics`
- **When:** Phase names checked
- **Then:** `"capture"`, `"validate"`, `"process"`, `"report"` present

### TC-06: Exit code zero
- **Given:** Compiled binary
- **When:** Run
- **Then:** `0`

## Edge Cases
- Label `"Scheduler"` is single-word; case must match exactly (Title-case)
- TTA schedulers use a static schedule table; this example models phase costs only

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Time Triggered Architecture | Scheduler | total=5 | module=TimeTriggeredKernel`
- Exit code `0`
